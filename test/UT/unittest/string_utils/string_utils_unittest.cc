#include <gtest/gtest.h>
#include "string_utils.h"
#include <string>
#include <vector>

// ========== Tests for: toUpper ==========
TEST(ToupperTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.toUpper("Hello World"), "HELLO WORLD");
}

TEST(ToupperTest, AllLowercase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.toUpper("hello"), "HELLO");
}

TEST(ToupperTest, AllUppercase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.toUpper("WORLD"), "WORLD");
}

TEST(ToupperTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.toUpper(""), "");
}

TEST(ToupperTest, MixedCaseWithNumbers) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.toUpper("Test123abc"), "TEST123ABC");
}

// ========== Tests for: toLower ==========
TEST(TolowerTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.toLower("Hello World"), "hello world");
}

TEST(TolowerTest, AllUppercase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.toLower("ALL CAPS"), "all caps");
}

TEST(TolowerTest, AllLowercase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.toLower("already lower"), "already lower");
}

TEST(TolowerTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.toLower(""), "");
}

TEST(TolowerTest, MixedCaseWithNumbersAndSymbols) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.toLower("AbC123!@#xYz"), "abc123!@#xyz");
}

// ========== Tests for: capitalize ==========
TEST(CapitalizeTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.capitalize("hello"), "Hello");
}

TEST(CapitalizeTest, AlreadyCapitalized) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.capitalize("Hello"), "Hello");
}

TEST(CapitalizeTest, AllLower) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.capitalize("WORLD"), "World");
}

TEST(CapitalizeTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.capitalize(""), "");
}

TEST(CapitalizeTest, SingleCharacter) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.capitalize("a"), "A");
}

// ========== Tests for: trim ==========
TEST(TrimTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trim("  hello world  "), "hello world");
}

TEST(TrimTest, AlreadyTrimmed) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trim("hello world"), "hello world");
}

TEST(TrimTest, WhitespaceOnly) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trim("   \t\n\r  "), "");
}

TEST(TrimTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trim(""), "");
}

TEST(TrimTest, MixedWhitespace) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trim("\t  hello\t\n"), "hello");
}

// ========== Tests for: titleCase ==========
TEST(TitlecaseTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.titleCase("hello world"), "Hello World");
}

TEST(TitlecaseTest, MixedCaseInput) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.titleCase("hELLo WoRLD"), "Hello World");
}

TEST(TitlecaseTest, MultipleSpaces) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.titleCase("  hello   world  "), "  Hello   World  ");
}

TEST(TitlecaseTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.titleCase(""), "");
}

TEST(TitlecaseTest, SingleWord) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.titleCase("hello"), "Hello");
}

// ========== Tests for: trimLeft ==========
TEST(TrimleftTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trimLeft("  hello world"), "hello world");
    EXPECT_EQ(obj.trimLeft("\thello\tworld"), "hello\tworld");
    EXPECT_EQ(obj.trimLeft("\nhello\nworld"), "hello\nworld");
    EXPECT_EQ(obj.trimLeft("\r\nhello\r\n"), "hello\r\n");
}

TEST(TrimleftTest, MultipleWhitespace) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trimLeft("   \t\n\r  trimmed"), "trimmed");
    EXPECT_EQ(obj.trimLeft("no_leading_spaces"), "no_leading_spaces");
}

TEST(TrimleftTest, AllWhitespace) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trimLeft("   "), "");
    EXPECT_EQ(obj.trimLeft("\t\n\r"), "");
    EXPECT_EQ(obj.trimLeft(" \t \n \r "), "");
}

TEST(TrimleftTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trimLeft(""), "");
}

TEST(TrimleftTest, MixedContent) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trimLeft("  \t  spaces and\ttabs  "), "spaces and\ttabs  ");
    EXPECT_EQ(obj.trimLeft("\n\n\nnewlines"), "newlines");
}

// ========== Tests for: trimRight ==========
TEST(TrimrightTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trimRight("Hello World   "), "Hello World");
    EXPECT_EQ(obj.trimRight("  test  "), "  test");
}

TEST(TrimrightTest, TabsAndNewlines) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trimRight("Hello\t\n"), "Hello");
    EXPECT_EQ(obj.trimRight("Test\r\n  \t"), "Test");
}

TEST(TrimrightTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trimRight(""), "");
}

TEST(TrimrightTest, OnlyWhitespace) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trimRight("   "), "");
    EXPECT_EQ(obj.trimRight("\t\n\r"), "");
}

TEST(TrimrightTest, NoTrailingWhitespace) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.trimRight("Hello"), "Hello");
    EXPECT_EQ(obj.trimRight("  test"), "  test");
}

// ========== Tests for: reverse ==========
TEST(ReverseTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.reverse("hello"), "olleh");
}

TEST(ReverseTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.reverse(""), "");
}

TEST(ReverseTest, SingleCharacter) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.reverse("a"), "a");
}

TEST(ReverseTest, Spaces) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.reverse("hello world"), "dlrow olleh");
}

TEST(ReverseTest, SpecialCharacters) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.reverse("!@#$%"), "%$#@!");
}

// ========== Tests for: padRight ==========
TEST(PadrightTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.padRight("hello", 10, ' '), "hello     ");
    EXPECT_EQ(obj.padRight("test", 8, '-'), "test----");
}

TEST(PadrightTest, ExactlyWidth) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.padRight("hello", 5, 'x'), "hello");
}

TEST(PadrightTest, ShorterWidth) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.padRight("hi", 3, '*'), "hi*");
}

TEST(PadrightTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.padRight("", 5, '#'), "#####");
}

TEST(PadrightTest, ZeroWidth) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.padRight("test", 0, 'a'), "test");
}

// ========== Tests for: contains ==========
TEST(ContainsTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.contains("Hello, World!", "World"), true);
    EXPECT_EQ(obj.contains("Hello, World!", "world"), false);
}

TEST(ContainsTest, EmptySubstring) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.contains("Hello", ""), true);
}

TEST(ContainsTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.contains("", "test"), false);
}

TEST(ContainsTest, FullMatch) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.contains("test", "test"), true);
}

TEST(ContainsTest, SubstringAtEnd) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.contains("HelloWorld", "World"), true);
    EXPECT_EQ(obj.contains("HelloWorld", "Hello"), true);
}

// ========== Tests for: padLeft ==========
TEST(PadleftTest, NormalCase) {
    strutil::StringUtils obj;
    auto result = obj.padLeft("hello", 10, ' ');
    EXPECT_EQ(result, "     hello");
}

TEST(PadleftTest, WidthEqualToLength) {
    strutil::StringUtils obj;
    auto result = obj.padLeft("hello", 5, ' ');
    EXPECT_EQ(result, "hello");
}

TEST(PadleftTest, WidthLessThanLength) {
    strutil::StringUtils obj;
    auto result = obj.padLeft("hello", 3, ' ');
    EXPECT_EQ(result, "hello");
}

TEST(PadleftTest, EmptyString) {
    strutil::StringUtils obj;
    auto result = obj.padLeft("", 5, 'x');
    EXPECT_EQ(result, "xxxxx");
}

TEST(PadleftTest, NonSpaceFillCharacter) {
    strutil::StringUtils obj;
    auto result = obj.padLeft("test", 8, '0');
    EXPECT_EQ(result, "0000test");
}

// ========== Tests for: endsWith ==========
TEST(EndswithTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.endsWith("HelloWorld", "World"), true);
    EXPECT_EQ(obj.endsWith("HelloWorld", "Hello"), false);
}

TEST(EndswithTest, EmptySuffix) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.endsWith("Hello", ""), true);
}

TEST(EndswithTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.endsWith("", "Hello"), false);
}

TEST(EndswithTest, EqualStrings) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.endsWith("Hello", "Hello"), true);
}

TEST(EndswithTest, LongerSuffix) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.endsWith("Hi", "Hello"), false);
}

// ========== Tests for: isPalindrome ==========
TEST(IspalindromeTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.isPalindrome("A man a plan a canal Panama"), true);
}

TEST(IspalindromeTest, CaseInsensitive) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.isPalindrome("RaceCar"), true);
}

TEST(IspalindromeTest, NotPalindrome) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.isPalindrome("Hello World"), false);
}

TEST(IspalindromeTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.isPalindrome(""), true);
}

TEST(IspalindromeTest, SingleCharacter) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.isPalindrome("a"), true);
}

// ========== Tests for: startsWith ==========
TEST(StartswithTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.startsWith("Hello World", "Hello"), true);
    EXPECT_EQ(obj.startsWith("Hello World", "World"), false);
    EXPECT_EQ(obj.startsWith("C++ Programming", "C++"), true);
}

TEST(StartswithTest, EmptyPrefix) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.startsWith("Hello", ""), true);
    EXPECT_EQ(obj.startsWith("", ""), true);
}

TEST(StartswithTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.startsWith("", "Hello"), false);
}

TEST(StartswithTest, PrefixLongerThanString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.startsWith("Hi", "Hello"), false);
    EXPECT_EQ(obj.startsWith("Test", "Testing"), false);
}

TEST(StartswithTest, ExactMatch) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.startsWith("Hello", "Hello"), true);
    EXPECT_EQ(obj.startsWith("", ""), true);
}

// ========== Tests for: isBlank ==========
TEST(IsblankTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.isBlank("hello"), false);
}

TEST(IsblankTest, AllWhitespace) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.isBlank("   \t\n  "), true);
}

TEST(IsblankTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.isBlank(""), true);
}

TEST(IsblankTest, MixedWhitespace) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.isBlank(" \t \n "), true);
}

TEST(IsblankTest, LeadingTrailingWhitespace) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.isBlank("  hello  "), false);
}

// ========== Tests for: replaceAll ==========
TEST(ReplaceallTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.replaceAll("hello world", "world", "universe"), "hello universe");
}

TEST(ReplaceallTest, MultipleReplacements) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.replaceAll("foo bar foo bar", "foo", "baz"), "baz bar baz bar");
}

TEST(ReplaceallTest, EmptySubstringToReplace) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.replaceAll("test", "", "x"), "test");
}

TEST(ReplaceallTest, NoOccurrences) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.replaceAll("hello", "xyz", "abc"), "hello");
}

TEST(ReplaceallTest, OverlappingMatches) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.replaceAll("aaa", "aa", "b"), "ba");
}

// ========== Tests for: replaceFirst ==========
TEST(ReplacefirstTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.replaceFirst("hello world", "world", "there"), "hello there");
}

TEST(ReplacefirstTest, MultipleOccurrences) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.replaceFirst("foo bar foo bar", "foo", "baz"), "baz bar foo bar");
}

TEST(ReplacefirstTest, EmptySearchString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.replaceFirst("test", "", "replaced"), "test");
}

TEST(ReplacefirstTest, NoMatch) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.replaceFirst("hello", "xyz", "abc"), "hello");
}

TEST(ReplacefirstTest, ReplaceFirstOfMultiple) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.replaceFirst("abc abc abc", "abc", "x"), "x abc abc");
}

// ========== Tests for: split ==========
TEST(SplitTest, NormalCase) {
    strutil::StringUtils obj;
    auto result = obj.split("apple,banana,cherry", ",");
    EXPECT_EQ(result.size(), 3);
    EXPECT_EQ(result[0], "apple");
    EXPECT_EQ(result[1], "banana");
    EXPECT_EQ(result[2], "cherry");
}

TEST(SplitTest, SingleDelimiter) {
    strutil::StringUtils obj;
    auto result = obj.split("hello,world", ",");
    EXPECT_EQ(result.size(), 2);
    EXPECT_EQ(result[0], "hello");
    EXPECT_EQ(result[1], "world");
}

TEST(SplitTest, EmptyStringWithDelimiter) {
    strutil::StringUtils obj;
    auto result = obj.split("", ",");
    EXPECT_EQ(result.size(), 1);
    EXPECT_EQ(result[0], "");
}

TEST(SplitTest, NoDelimiterFound) {
    strutil::StringUtils obj;
    auto result = obj.split("hello", ",");
    EXPECT_EQ(result.size(), 1);
    EXPECT_EQ(result[0], "hello");
}

TEST(SplitTest, MultipleConsecutiveDelimiters) {
    strutil::StringUtils obj;
    auto result = obj.split("a,,b", ",");
    EXPECT_EQ(result.size(), 3);
    EXPECT_EQ(result[0], "a");
    EXPECT_EQ(result[1], "");
    EXPECT_EQ(result[2], "b");
}

TEST(SplitTest, EmptyDelimiter) {
    strutil::StringUtils obj;
    auto result = obj.split("hello", "");
    EXPECT_EQ(result.size(), 1);
    EXPECT_EQ(result[0], "hello");
}

TEST(SplitTest, MultiCharDelimiter) {
    strutil::StringUtils obj;
    auto result = obj.split("one+++two+++three", "+++");
    EXPECT_EQ(result.size(), 3);
    EXPECT_EQ(result[0], "one");
    EXPECT_EQ(result[1], "two");
    EXPECT_EQ(result[2], "three");
}

// ========== Tests for: repeat ==========
TEST(RepeatTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.repeat("abc", 3), "abcabcabc");
}

TEST(RepeatTest, Single_repetition) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.repeat("hello", 1), "hello");
}

TEST(RepeatTest, Zero_repetitions) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.repeat("test", 0), "");
}

TEST(RepeatTest, Negative_repetitions) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.repeat("test", -5), "");
}

TEST(RepeatTest, Empty_string) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.repeat("", 5), "");
}

// ========== Tests for: join ==========
TEST(JoinTest, NormalCase) {
    strutil::StringUtils obj;
    std::vector<std::string> parts = {"apple", "banana", "cherry"};
    auto result = obj.join(parts, ", ");
    EXPECT_EQ(result, "apple, banana, cherry");
}

TEST(JoinTest, SingleElement) {
    strutil::StringUtils obj;
    std::vector<std::string> parts = {"single"};
    auto result = obj.join(parts, " - ");
    EXPECT_EQ(result, "single");
}

TEST(JoinTest, EmptyVector) {
    strutil::StringUtils obj;
    std::vector<std::string> parts = {};
    auto result = obj.join(parts, "x");
    EXPECT_EQ(result, "");
}

TEST(JoinTest, EmptyDelimiter) {
    strutil::StringUtils obj;
    std::vector<std::string> parts = {"one", "two", "three"};
    auto result = obj.join(parts, "");
    EXPECT_EQ(result, "onetwothree");
}

TEST(JoinTest, MultipleCharacterDelimiter) {
    strutil::StringUtils obj;
    std::vector<std::string> parts = {"a", "b", "c"};
    auto result = obj.join(parts, "|||");
    EXPECT_EQ(result, "a|||b|||c");
}

// ========== Tests for: countChar ==========
TEST(CountcharTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.countChar("hello", 'l'), 2);
}

TEST(CountcharTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.countChar("", 'a'), 0);
}

TEST(CountcharTest, NoOccurrences) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.countChar("hello", 'x'), 0);
}

TEST(CountcharTest, AllCharactersMatch) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.countChar("aaaa", 'a'), 4);
}

TEST(CountcharTest, MixedCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.countChar("HelloWorld", 'l'), 3);
}

// ========== Tests for: countWords ==========
TEST(CountwordsTest, NormalCase) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.countWords("Hello world"), 2);
}

TEST(CountwordsTest, EmptyString) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.countWords(""), 0);
}

TEST(CountwordsTest, MultipleSpaces) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.countWords("Hello   world   test"), 3);
}

TEST(CountwordsTest, LeadingTrailingSpaces) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.countWords("  Hello world  "), 2);
}

TEST(CountwordsTest, SingleWord) {
    strutil::StringUtils obj;
    EXPECT_EQ(obj.countWords("Hello"), 1);
}
