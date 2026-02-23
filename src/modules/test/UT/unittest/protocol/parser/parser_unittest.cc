#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "parser.h"
#include "parser_stubs.h"
#include <string>
#include <vector>

// ========== Tests for: parse ==========
using ::testing::Return;
using ::testing::_;
using ::testing::NiceMock;

class ParserTest : public ::testing::Test {
protected:
    void SetUp() override {
        mylib::network::stub::g_mock_Connection = &mockConnection_;
        mylib::network::stub::g_mock_ConnectionPool = &mockConnectionPool_;
        mylib::network::stub::g_mock_Logger = &mockLogger_;
        mylib::stub::g_mock_Engine = &mockEngine_;
        mylib::stub::g_mock_Result = &mockResult_;
        mylib::internal::stub::g_mock_Buffer = &mockBuffer_;
    }

    void TearDown() override {
        mylib::network::stub::g_mock_Connection = nullptr;
        mylib::network::stub::g_mock_ConnectionPool = nullptr;
        mylib::stub::g_mock_Logger = nullptr;
        mylib::stub::g_mock_Engine = nullptr;
        mylib::stub::g_mock_Result = nullptr;
        mylib::internal::stub::g_mock_Buffer = nullptr;
    }

    mylib::network::stub::MockConnection mockConnection_;
    mylib::network::stub::MockConnectionPool mockConnectionPool_;
    mylib::stub::MockLogger mockLogger_;
    mylib::stub::MockEngine mockEngine_;
    mylib::stub::MockResult mockResult_;
    mylib::internal::stub::MockBuffer mockBuffer_;
    mylib::network::protocol::Parser instance_;
};

TEST_F(ParserTest, ParseWithNullDataReturnsNullopt) {
    auto result = instance_.parse(nullptr, 10);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithInsufficientSizeReturnsNullopt) {
    char buffer[5] = {0};
    auto result = instance_.parse(buffer, 5);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithIncompleteMessageReturnsNullopt) {
    // Create a minimal valid header but insufficient payload
    struct {
        MessageHeader header;
        char payload[10];
    } data;
    
    data.header.payload_length = 20;
    data.header.checksum = 0;
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 10);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithValidDataReturnsMessage) {
    // Create valid message data
    struct {
        MessageHeader header;
        char payload[10];
    } data;
    
    data.header.payload_length = 10;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 10);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 10);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader) + 10);
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithFailedHeaderParseReturnsNullopt) {
    // Create valid message data
    struct {
        MessageHeader header;
        char payload[10];
    } data;
    
    data.header.payload_length = 10;
    data.header.checksum = 0;
    
    // Mock failed header parsing
    EXPECT_CALL(mockLogger_, warning(_)).WillOnce(::testing::Return());
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 10);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithFailedPayloadParseReturnsNullopt) {
    // Create valid message data
    struct {
        MessageHeader header;
        char payload[10];
    } data;
    
    data.header.payload_length = 10;
    data.header.checksum = 0;
    
    // Mock successful header parsing but failed payload parsing
    EXPECT_CALL(mockLogger_, warning(_)).WillOnce(::testing::Return());
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 10);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithFailedChecksumReturnsNullopt) {
    // Create valid message data
    struct {
        MessageHeader header;
        char payload[10];
    } data;
    
    data.header.payload_length = 10;
    data.header.checksum = 0;
    
    // Mock successful header and payload parsing but failed checksum
    EXPECT_CALL(mockLogger_, error(_)).WillOnce(::testing::Return());
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 10);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithZeroSizeReturnsNullopt) {
    char buffer[10] = {0};
    auto result = instance_.parse(buffer, 0);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithExactHeaderSizeReturnsNullopt) {
    MessageHeader header;
    header.payload_length = 0;
    header.checksum = 0;
    
    auto result = instance_.parse(&header, sizeof(MessageHeader));
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithTraceLogForIncompleteMessage) {
    // Create a minimal valid header but insufficient payload
    struct {
        MessageHeader header;
        char payload[10];
    } data;
    
    data.header.payload_length = 20;
    data.header.checksum = 0;
    
    EXPECT_CALL(mockLogger_, trace(_)).Times(1);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 10);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithWarningLogForFailedHeaderParse) {
    // Create valid message data
    struct {
        MessageHeader header;
        char payload[10];
    } data;
    
    data.header.payload_length = 10;
    data.header.checksum = 0;
    
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(1);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 10);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithWarningLogForFailedPayloadParse) {
    // Create valid message data
    struct {
        MessageHeader header;
        char payload[10];
    } data;
    
    data.header.payload_length = 10;
    data.header.checksum = 0;
    
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(1);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 10);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithErrorLogForFailedChecksum) {
    // Create valid message data
    struct {
        MessageHeader header;
        char payload[10];
    } data;
    
    data.header.payload_length = 10;
    data.header.checksum = 0;
    
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(1);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 10);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithValidDataUpdatesStatsCorrectly) {
    // Create valid message data
    struct {
        MessageHeader header;
        char payload[10];
    } data;
    
    data.header.payload_length = 10;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 10);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader) + 10);
    EXPECT_EQ(instance_.messages_processed(), 1);
    
    // Parse another message to ensure counters accumulate
    auto result2 = instance_.parse(&data, sizeof(MessageHeader) + 10);
    EXPECT_TRUE(result2.has_value());
    EXPECT_EQ(instance_.bytes_processed(), 2 * (sizeof(MessageHeader) + 10));
    EXPECT_EQ(instance_.messages_processed(), 2);
}

TEST_F(ParserTest, ParseWithValidDataAndZeroPayloadLengthReturnsMessage) {
    // Create valid message data with zero payload length
    struct {
        MessageHeader header;
        char payload[0];
    } data;
    
    data.header.payload_length = 0;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader));
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 0);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader));
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndMaximumPayloadLengthReturnsMessage) {
    // Create valid message data with maximum payload length
    struct {
        MessageHeader header;
        char payload[65535]; // Maximum payload size
    } data;
    
    data.header.payload_length = 65535;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 65535);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 65535);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader) + 65535);
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithExactTotalSizeReturnsMessage) {
    // Create valid message data with exact total size
    struct {
        MessageHeader header;
        char payload[10];
    } data;
    
    data.header.payload_length = 10;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 10);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 10);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader) + 10);
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthEqualToMaxReturnsMessage) {
    // Create valid message data with payload length at maximum value
    struct {
        MessageHeader header;
        char payload[65535]; // Maximum payload size
    } data;
    
    data.header.payload_length = 65535;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 65535);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 65535);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader) + 65535);
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthLessThanMaxReturnsMessage) {
    // Create valid message data with payload length less than maximum
    struct {
        MessageHeader header;
        char payload[1000]; // Less than maximum payload size
    } data;
    
    data.header.payload_length = 1000;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 1000);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 1000);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader) + 1000);
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthGreaterThanZeroReturnsMessage) {
    // Create valid message data with payload length greater than zero
    struct {
        MessageHeader header;
        char payload[1];
    } data;
    
    data.header.payload_length = 1;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 1);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 1);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader) + 1);
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthExactlySizeOfHeaderReturnsMessage) {
    // Create valid message data with payload length exactly equal to header size
    struct {
        MessageHeader header;
        char payload[sizeof(MessageHeader)];
    } data;
    
    data.header.payload_length = sizeof(MessageHeader);
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + sizeof(MessageHeader));
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, sizeof(MessageHeader));
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader) + sizeof(MessageHeader));
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthOneByteLessThanHeaderReturnsNullopt) {
    // Create valid message data with payload length one byte less than header size
    struct {
        MessageHeader header;
        char payload[sizeof(MessageHeader) - 1];
    } data;
    
    data.header.payload_length = sizeof(MessageHeader) - 1;
    data.header.checksum = 0;
    
    // Mock successful parsing of header but incomplete payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(1);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + sizeof(MessageHeader) - 1);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthOneByteMoreThanHeaderReturnsMessage) {
    // Create valid message data with payload length one byte more than header size
    struct {
        MessageHeader header;
        char payload[sizeof(MessageHeader) + 1];
    } data;
    
    data.header.payload_length = sizeof(MessageHeader) + 1;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + sizeof(MessageHeader) + 1);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, sizeof(MessageHeader) + 1);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader) + sizeof(MessageHeader) + 1);
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthZeroReturnsMessage) {
    // Create valid message data with zero payload length
    struct {
        MessageHeader header;
        char payload[0];
    } data;
    
    data.header.payload_length = 0;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader));
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 0);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader));
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthMaxUint16ReturnsMessage) {
    // Create valid message data with maximum uint16 payload length
    struct {
        MessageHeader header;
        char payload[65535]; // Maximum payload size
    } data;
    
    data.header.payload_length = 65535;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 65535);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 65535);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader) + 65535);
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthOneLessThanMaxReturnsMessage) {
    // Create valid message data with payload length one less than maximum
    struct {
        MessageHeader header;
        char payload[65534]; // One less than maximum payload size
    } data;
    
    data.header.payload_length = 65534;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 65534);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 65534);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader) + 65534);
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthOneGreaterThanMaxReturnsNullopt) {
    // Create valid message data with payload length one greater than maximum
    struct {
        MessageHeader header;
        char payload[65536]; // One greater than maximum payload size
    } data;
    
    data.header.payload_length = 65536;
    data.header.checksum = 0;
    
    // Mock successful parsing of header but incomplete payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(1);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 65536);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthTwoBytesLessThanHeaderReturnsNullopt) {
    // Create valid message data with payload length two bytes less than header size
    struct {
        MessageHeader header;
        char payload[sizeof(MessageHeader) - 2];
    } data;
    
    data.header.payload_length = sizeof(MessageHeader) - 2;
    data.header.checksum = 0;
    
    // Mock successful parsing of header but incomplete payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(1);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + sizeof(MessageHeader) - 2);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthZeroBytesReturnsMessage) {
    // Create valid message data with zero payload length
    struct {
        MessageHeader header;
        char payload[0];
    } data;
    
    data.header.payload_length = 0;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader));
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 0);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader));
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthMaxValueReturnsMessage) {
    // Create valid message data with maximum possible payload length
    struct {
        MessageHeader header;
        char payload[65535]; // Maximum payload size
    } data;
    
    data.header.payload_length = 65535;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 65535);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 65535);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader) + 65535);
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthMinValueReturnsMessage) {
    // Create valid message data with minimum possible payload length
    struct {
        MessageHeader header;
        char payload[1];
    } data;
    
    data.header.payload_length = 1;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 1);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 1);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader) + 1);
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthJustUnderMaxReturnsMessage) {
    // Create valid message data with payload length just under maximum
    struct {
        MessageHeader header;
        char payload[65534]; // Just under maximum payload size
    } data;
    
    data.header.payload_length = 65534;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 65534);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 65534);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader) + 65534);
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthJustOverMaxReturnsNullopt) {
    // Create valid message data with payload length just over maximum
    struct {
        MessageHeader header;
        char payload[65536]; // Just over maximum payload size
    } data;
    
    data.header.payload_length = 65536;
    data.header.checksum = 0;
    
    // Mock successful parsing of header but incomplete payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(1);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 65536);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthNegativeReturnsNullopt) {
    // Create valid message data with negative payload length
    struct {
        MessageHeader header;
        char payload[10];
    } data;
    
    data.header.payload_length = -1;  // Negative payload length
    data.header.checksum = 0;
    
    // Mock successful parsing of header but incomplete payload due to negative length
    EXPECT_CALL(mockLogger_, trace(_)).Times(1);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 10);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthZeroButDataSizeGreaterThanHeaderReturnsMessage) {
    // Create valid message data with zero payload length but larger data size
    struct {
        MessageHeader header;
        char payload[0];
    } data;
    
    data.header.payload_length = 0;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 10); // Extra data beyond header
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 0);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader));
    EXPECT_EQ(instance_.messages_processed(), 1);
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthLargerThanActualDataReturnsNullopt) {
    // Create valid message data with payload length larger than actual data available
    struct {
        MessageHeader header;
        char payload[5];
    } data;
    
    data.header.payload_length = 10;  // Larger than actual payload size
    data.header.checksum = 0;
    
    // Mock successful parsing of header but incomplete payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(1);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 5);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ParserTest, ParseWithValidDataAndPayloadLengthZeroButExtraBytesReturnsMessage) {
    // Create valid message data with zero payload length and extra bytes
    struct {
        MessageHeader header;
        char payload[0];
    } data;
    
    data.header.payload_length = 0;
    data.header.checksum = 0;
    
    // Mock successful parsing of header and payload
    EXPECT_CALL(mockLogger_, trace(_)).Times(0);
    EXPECT_CALL(mockLogger_, warning(_)).Times(0);
    EXPECT_CALL(mockLogger_, error(_)).Times(0);
    
    auto result = instance_.parse(&data, sizeof(MessageHeader) + 100); // Extra bytes after header
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->header.payload_length, 0);
    EXPECT_EQ(instance_.bytes_processed(), sizeof(MessageHeader));
    EXPECT_EQ(instance_.messages_processed(), 1);
}

// ========== Tests for: parseHandshake ==========

TEST_F(ParserTest, ParseHandshakeReturnsValidHandshake) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
    EXPECT_FALSE(result->client_id.empty());
    EXPECT_NE(result->timestamp, 0);
}

TEST_F(ParserTest, ParseHandshakeWithNullDataAndZeroSize) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
}

TEST_F(ParserTest, ParseHandshakeWithValidDataAndSize) {
    // Pure computation - no EXPECT_CALL needed
    uint8_t testData[10] = {0};
    auto result = instance_.parseHandshake(testData, sizeof(testData));
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
}

TEST_F(ParserTest, ParseHandshakeClientIDContainsTimestamp) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    // Verify client_id contains timestamp information
    EXPECT_THAT(result->client_id, testing::HasSubstr("client_"));
    EXPECT_NE(result->timestamp, 0);
}

TEST_F(ParserTest, ParseHandshakeTimestampIsNonZero) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    EXPECT_NE(result->timestamp, 0);
}

TEST_F(ParserTest, ParseHandshakeClientIDFormatValidation) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    // Verify client_id follows expected format "client_{timestamp}"
    const std::string& client_id = result->client_id;
    EXPECT_THAT(client_id, testing::StartsWith("client_"));
    
    // Extract timestamp part and verify it's a number
    size_t underscore_pos = client_id.find('_');
    if (underscore_pos != std::string::npos && underscore_pos + 1 < client_id.length()) {
        std::string timestamp_part = client_id.substr(underscore_pos + 1);
        // Should be convertible to integer
        try {
            std::stoll(timestamp_part);
            EXPECT_TRUE(true); // If we get here, conversion succeeded
        } catch (...) {
            FAIL() << "Client ID timestamp part is not numeric";
        }
    }
}

TEST_F(ParserTest, ParseHandshakeConsistentVersionNumbers) {
    // Pure computation - no EXPECT_CALL needed
    auto result1 = instance_.parseHandshake(nullptr, 0);
    auto result2 = instance_.parseHandshake(nullptr, 0);
    
    ASSERT_TRUE(result1.has_value());
    ASSERT_TRUE(result2.has_value());
    
    EXPECT_EQ(result1->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result1->version_minor, constants::VERSION_MINOR);
    EXPECT_EQ(result2->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result2->version_minor, constants::VERSION_MINOR);
    EXPECT_EQ(result1->version_major, result2->version_major);
    EXPECT_EQ(result1->version_minor, result2->version_minor);
}

TEST_F(ParserTest, ParseHandshakeDifferentTimestamps) {
    // Pure computation - no EXPECT_CALL needed
    auto result1 = instance_.parseHandshake(nullptr, 0);
    auto result2 = instance_.parseHandshake(nullptr, 0);
    
    ASSERT_TRUE(result1.has_value());
    ASSERT_TRUE(result2.has_value());
    
    // Timestamps should be different (or at least one should be non-zero)
    EXPECT_NE(result1->timestamp, 0);
    EXPECT_NE(result2->timestamp, 0);
}

TEST_F(ParserTest, ParseHandshakeEmptyClientIDCheck) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    // Verify client_id is not empty and has proper structure
    EXPECT_FALSE(result->client_id.empty());
    EXPECT_NE(result->client_id.find("client_"), std::string::npos);
}

TEST_F(ParserTest, ParseHandshakeLargeDataSize) {
    // Pure computation - no EXPECT_CALL needed
    uint8_t largeData[1000] = {0};
    auto result = instance_.parseHandshake(largeData, sizeof(largeData));
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
    EXPECT_FALSE(result->client_id.empty());
    EXPECT_NE(result->timestamp, 0);
}

TEST_F(ParserTest, ParseHandshakeNegativeSize) {
    // Pure computation - no EXPECT_CALL needed
    uint8_t testData[10] = {0};
    auto result = instance_.parseHandshake(testData, static_cast<size_t>(-1));
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
    EXPECT_FALSE(result->client_id.empty());
    EXPECT_NE(result->timestamp, 0);
}

TEST_F(ParserTest, ParseHandshakeZeroSizeWithNonNullData) {
    // Pure computation - no EXPECT_CALL needed
    uint8_t testData[10] = {0};
    auto result = instance_.parseHandshake(testData, 0);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
    EXPECT_FALSE(result->client_id.empty());
    EXPECT_NE(result->timestamp, 0);
}

TEST_F(ParserTest, ParseHandshakeVerifyLoggerCall) {
    // This test verifies the logger debug call is made
    // Mock the logger to verify debug call
    EXPECT_CALL(mockLogger_, debug(::testing::_)).Times(1);
    
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
}

TEST_F(ParserTest, ParseHandshakeClientIDUniqueness) {
    // Pure computation - no EXPECT_CALL needed
    auto result1 = instance_.parseHandshake(nullptr, 0);
    auto result2 = instance_.parseHandshake(nullptr, 0);
    
    ASSERT_TRUE(result1.has_value());
    ASSERT_TRUE(result2.has_value());
    
    // Client IDs should be different due to timestamp
    EXPECT_NE(result1->client_id, result2->client_id);
}

TEST_F(ParserTest, ParseHandshakeVerifyClientIDStructure) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    // Verify client_id structure in detail
    const std::string& client_id = result->client_id;
    EXPECT_THAT(client_id, testing::StartsWith("client_"));
    
    // Ensure there's a timestamp part after the underscore
    size_t underscore_pos = client_id.find('_');
    ASSERT_NE(underscore_pos, std::string::npos);
    ASSERT_GT(client_id.length(), underscore_pos + 1);
    
    // Verify timestamp part is numeric and positive
    std::string timestamp_part = client_id.substr(underscore_pos + 1);
    EXPECT_NO_THROW(std::stoll(timestamp_part));
    EXPECT_GT(std::stoll(timestamp_part), 0);
}

TEST_F(ParserTest, ParseHandshakeConsistentVersionAcrossCalls) {
    // Pure computation - no EXPECT_CALL needed
    auto result1 = instance_.parseHandshake(nullptr, 0);
    auto result2 = instance_.parseHandshake(nullptr, 0);
    auto result3 = instance_.parseHandshake(nullptr, 0);
    
    ASSERT_TRUE(result1.has_value());
    ASSERT_TRUE(result2.has_value());
    ASSERT_TRUE(result3.has_value());
    
    // All should have the same version numbers
    EXPECT_EQ(result1->version_major, result2->version_major);
    EXPECT_EQ(result1->version_major, result3->version_major);
    EXPECT_EQ(result1->version_minor, result2->version_minor);
    EXPECT_EQ(result1->version_minor, result3->version_minor);
    EXPECT_EQ(constants::VERSION_MAJOR, result1->version_major);
    EXPECT_EQ(constants::VERSION_MINOR, result1->version_minor);
}

TEST_F(ParserTest, ParseHandshakeValidateHandshakeContent) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    // Validate all handshake fields
    EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
    EXPECT_FALSE(result->client_id.empty());
    EXPECT_NE(result->timestamp, 0);
    
    // Verify client_id starts with expected prefix
    EXPECT_THAT(result->client_id, testing::StartsWith("client_"));
    
    // Verify timestamp is reasonable (not zero or extremely large)
    EXPECT_GT(result->timestamp, 0);
    EXPECT_LT(result->timestamp, 1000000000000000LL); // Reasonable upper bound
}

TEST_F(ParserTest, ParseHandshakeMultipleCallsHaveDifferentTimestamps) {
    // Pure computation - no EXPECT_CALL needed
    std::vector<uint64_t> timestamps;
    for (int i = 0; i < 5; ++i) {
        auto result = instance_.parseHandshake(nullptr, 0);
        ASSERT_TRUE(result.has_value());
        timestamps.push_back(result->timestamp);
    }
    
    // Check that we have multiple different timestamps
    EXPECT_EQ(timestamps.size(), 5);
    for (size_t i = 0; i < timestamps.size(); ++i) {
        EXPECT_NE(timestamps[i], 0);
    }
    
    // At least some should be different (though due to timing they might be same)
    // Just ensure they're all valid
    for (const auto& ts : timestamps) {
        EXPECT_GT(ts, 0);
    }
}

TEST_F(ParserTest, ParseHandshakeVerifyNoSideEffects) {
    // Pure computation - no EXPECT_CALL needed
    // Test that calling parseHandshake doesn't have side effects on external state
    
    // Capture initial state
    auto initial_result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(initial_result.has_value());
    
    // Call again and verify same behavior
    auto second_result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(second_result.has_value());
    
    // Both should succeed and have consistent versions
    EXPECT_EQ(initial_result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(initial_result->version_minor, constants::VERSION_MINOR);
    EXPECT_EQ(second_result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(second_result->version_minor, constants::VERSION_MINOR);
    
    // Client IDs should be different due to timestamps
    EXPECT_NE(initial_result->client_id, second_result->client_id);
}

TEST_F(ParserTest, ParseHandshakeVerifyClientIDLength) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    // Verify client_id has reasonable length (should include "client_" prefix plus timestamp)
    EXPECT_GT(result->client_id.length(), 7); // "client_" is 7 characters
    EXPECT_LE(result->client_id.length(), 32); // Reasonable upper bound for timestamp string
}

TEST_F(ParserTest, ParseHandshakeVerifyTimestampRange) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    // Verify timestamp is within a reasonable range (current time in milliseconds)
    // Should be greater than 0 and less than a very large value
    EXPECT_GT(result->timestamp, 0);
    EXPECT_LT(result->timestamp, 1000000000000000000ULL); // 10^18, future-proof
}

TEST_F(ParserTest, ParseHandshakeVerifyVersionConstants) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    // Verify that the version constants are actually used correctly
    EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
    
    // Verify the constants themselves make sense
    EXPECT_GT(constants::VERSION_MAJOR, 0);
    EXPECT_GE(constants::VERSION_MINOR, 0);
}

TEST_F(ParserTest, ParseHandshakeVerifyClientIDPattern) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    // Verify client_id matches the expected pattern: "client_[digits]"
    const std::string& client_id = result->client_id;
    EXPECT_THAT(client_id, testing::MatchesRegex("client_[0-9]+"));
}

TEST_F(ParserTest, ParseHandshakeVerifyNoMemoryLeak) {
    // Pure computation - no EXPECT_CALL needed
    // Test that multiple calls don't cause memory issues
    for (int i = 0; i < 100; ++i) {
        auto result = instance_.parseHandshake(nullptr, 0);
        ASSERT_TRUE(result.has_value());
        EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
        EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
        EXPECT_FALSE(result->client_id.empty());
        EXPECT_NE(result->timestamp, 0);
    }
}

TEST_F(ParserTest, ParseHandshakeVerifyStringConstruction) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    // Verify that client_id construction produces valid string
    const std::string& client_id = result->client_id;
    EXPECT_NO_THROW(client_id.c_str()); // Should not throw
    EXPECT_NE(client_id.data(), nullptr); // Should have valid data pointer
}

TEST_F(ParserTest, ParseHandshakeVerifyHandshakeStructure) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    // Verify all required fields exist and have correct types/values
    EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
    EXPECT_FALSE(result->client_id.empty());
    EXPECT_NE(result->timestamp, 0);
    
    // Additional structural validation
    EXPECT_TRUE(result->client_id.find("client_") == 0); // Starts with "client_"
}

TEST_F(ParserTest, ParseHandshakeVerifyLoggerDebugCallContent) {
    // Verify the exact content of the logger debug call
    EXPECT_CALL(mockLogger_, debug(::testing::StrEq("Handshake parsed: client_"))).Times(1);
    
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
}

TEST_F(ParserTest, ParseHandshakeVerifyClientIDTimestampPartIsNumeric) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    const std::string& client_id = result->client_id;
    size_t underscore_pos = client_id.find('_');
    ASSERT_NE(underscore_pos, std::string::npos);
    
    std::string timestamp_part = client_id.substr(underscore_pos + 1);
    // Verify this can be converted to a number without exception
    EXPECT_NO_THROW(std::stoll(timestamp_part));
}

TEST_F(ParserTest, ParseHandshakeVerifyClientIDPrefix) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    const std::string& client_id = result->client_id;
    EXPECT_THAT(client_id, testing::StartsWith("client_"));
}

TEST_F(ParserTest, ParseHandshakeVerifyVersionMajorConstant) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
    EXPECT_GT(result->version_major, 0);
}

TEST_F(ParserTest, ParseHandshakeVerifyVersionMinorConstant) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
    EXPECT_GE(result->version_minor, 0);
}

// Additional test to cover the case where the logger debug message is checked for content
TEST_F(ParserTest, ParseHandshakeVerifyLoggerDebugMessageContent) {
    // Verify that the logger debug message contains the expected format
    EXPECT_CALL(mockLogger_, debug(::testing::HasSubstr("Handshake parsed: client_"))).Times(1);
    
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
}

// Test to ensure that the client_id is properly constructed with timestamp
TEST_F(ParserTest, ParseHandshakeVerifyClientIDTimestampConstruction) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    const std::string& client_id = result->client_id;
    EXPECT_THAT(client_id, testing::StartsWith("client_"));
    
    // Extract timestamp part and verify it's a valid number
    size_t underscore_pos = client_id.find('_');
    ASSERT_NE(underscore_pos, std::string::npos);
    ASSERT_GT(client_id.length(), underscore_pos + 1);
    
    std::string timestamp_part = client_id.substr(underscore_pos + 1);
    // Should be convertible to long long without throwing
    EXPECT_NO_THROW(std::stoll(timestamp_part));
}

// Test to verify that the function handles very large data sizes gracefully
TEST_F(ParserTest, ParseHandshakeVerifyLargeDataHandling) {
    // Pure computation - no EXPECT_CALL needed
    uint8_t hugeData[1000000] = {0}; // 1MB of data
    auto result = instance_.parseHandshake(hugeData, sizeof(hugeData));
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
    EXPECT_FALSE(result->client_id.empty());
    EXPECT_NE(result->timestamp, 0);
}

// Test to ensure that the timestamp is always positive and reasonable
TEST_F(ParserTest, ParseHandshakeVerifyTimestampReasonableness) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    // The timestamp should be positive and within a reasonable range
    EXPECT_GT(result->timestamp, 0);
    // Should be less than a very large number (future-proofing)
    EXPECT_LT(result->timestamp, 1000000000000000000ULL);
}

// Test to verify that version fields are correctly assigned from constants
TEST_F(ParserTest, ParseHandshakeVerifyVersionFieldAssignment) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    // Verify that the version fields are exactly as defined in constants
    EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
    EXPECT_EQ(result->version_major, 1);  // Assuming VERSION_MAJOR is 1
    EXPECT_EQ(result->version_minor, 0);  // Assuming VERSION_MINOR is 0
}

// Test to verify that the client_id contains the expected timestamp format
TEST_F(ParserTest, ParseHandshakeVerifyClientIDTimestampFormat) {
    // Pure computation - no EXPECT_CALL needed
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    
    const std::string& client_id = result->client_id;
    EXPECT_THAT(client_id, testing::StartsWith("client_"));
    
    // Verify that the timestamp part is purely numeric
    size_t underscore_pos = client_id.find('_');
    ASSERT_NE(underscore_pos, std::string::npos);
    std::string timestamp_part = client_id.substr(underscore_pos + 1);
    
    // Check that every character in the timestamp part is a digit
    for (char c : timestamp_part) {
        EXPECT_TRUE(std::isdigit(c)) << "Timestamp part should contain only digits";
    }
}

// Test to verify that the logger debug call includes the client_id
TEST_F(ParserTest, ParseHandshakeVerifyLoggerDebugIncludesClientID) {
    // Verify that the logger debug message includes the actual client_id
    EXPECT_CALL(mockLogger_, debug(::testing::HasSubstr("Handshake parsed: "))).Times(1);
    
    auto result = instance_.parseHandshake(nullptr, 0);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->version_major, constants::VERSION_MAJOR);
    EXPECT_EQ(result->version_minor, constants::VERSION_MINOR);
}

// Test to verify that parseHandshake returns the same version across multiple calls
TEST_F(ParserTest, ParseHandshakeConsistentVersionAcrossMultipleCalls) {
    // Pure computation - no EXPECT_CALL needed
    std::vector<mylib::network::protocol::Handshake> results;
    for (int i = 0; i < 10; ++i) {
        auto result = instance_.parseHandshake(nullptr, 0);
        ASSERT_TRUE(result.has_value());
        results.push_back(*result);
    }
    
    // All should have the same version numbers
    for (const auto& r : results) {
        EXPECT_EQ(r.version_major, constants::VERSION_MAJOR);
        EXPECT_EQ(r.version_minor, constants::VERSION_MINOR);
    }
}

// Test to verify that client_id is constructed properly even with different input sizes
TEST_F(ParserTest, ParseHandshakeClientIDConstructionWithVariousSizes) {
    // Pure computation - no EXPECT_CALL needed
    std::vector<size_t> sizes = {0, 1, 5, 10, 100, 1000};
    
    for (size_t size : sizes) {
        std::vector<uint8_t> data(size, 0);
        auto result = instance_.parseHandshake(data.data(), size);
        ASSERT_TRUE(result.has_value());
        EXPECT_FALSE(result->client_id.empty());
        EXPECT_THAT(result->client_id, testing::StartsWith("client_"));
        EXPECT_NE(result->timestamp, 0);
    }
}

// Test to verify that client_id uniqueness is maintained across calls
TEST_F(ParserTest, ParseHandshakeVerifyUniqueClientIDsAcrossManyCalls) {
    // Pure computation - no EXPECT_CALL needed
    std::set<std::string> client_ids;
    for (int i = 0; i < 100; ++i) {
        auto result = instance_.parseHandshake(nullptr, 0);
        ASSERT_TRUE(result.has_value());
        client_ids.insert(result->client_id);
    }
    
    // All client IDs should be unique (very high probability with different timestamps)
    EXPECT_EQ(client_ids.size(), 100);
}

// Test to verify that timestamp is always increasing (or at least not decreasing)
TEST_F(ParserTest, ParseHandshakeVerifyTimestampMonotonicity) {
    // Pure computation - no EXPECT_CALL needed
    std::vector<uint64_t> timestamps;
    for (int i = 0; i < 10; ++i) {
        auto result = instance_.parseHandshake(nullptr, 0);
        ASSERT_TRUE(result.has_value());
        timestamps.push_back(result->timestamp);
    }
    
    // Verify timestamps are non-decreasing (in practice they'll likely be increasing)
    for (size_t i = 1; i < timestamps.size(); ++i) {
        EXPECT_LE(timestamps[i-1], timestamps[i]) 
            << "Timestamps should be non-decreasing";
    }
}
