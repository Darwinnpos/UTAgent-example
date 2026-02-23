/**
 * converter.cpp - Type conversion utility class implementations
 */

// Windows 平台需要在 <cmath> 之前定义 _USE_MATH_DEFINES 才能使用 M_PI
#define _USE_MATH_DEFINES
#include <cmath>

#include "converter.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>

namespace convert {

// ============== StringConverter ==============

int StringConverter::toInt(const std::string& str) const {
    std::string trimmed = strUtils_.trim(str);
    if (trimmed.empty()) {
        throw std::invalid_argument("Empty string");
    }
    try {
        size_t pos;
        int result = std::stoi(trimmed, &pos);
        if (pos != trimmed.length()) {
            throw std::invalid_argument("Invalid integer");
        }
        return result;
    } catch (const std::out_of_range&) {
        throw std::out_of_range("Integer overflow");
    }
}

double StringConverter::toDouble(const std::string& str) const {
    std::string trimmed = strUtils_.trim(str);
    if (trimmed.empty()) {
        throw std::invalid_argument("Empty string");
    }
    try {
        size_t pos;
        double result = std::stod(trimmed, &pos);
        if (pos != trimmed.length()) {
            throw std::invalid_argument("Invalid double");
        }
        return result;
    } catch (const std::out_of_range&) {
        throw std::out_of_range("Double overflow");
    }
}

std::string StringConverter::fromInt(int value) const {
    return std::to_string(value);
}

std::string StringConverter::fromDouble(double value, int precision) const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision) << value;
    return oss.str();
}

// ============== BaseConverter ==============

std::string BaseConverter::intToHex(int value) const {
    std::ostringstream oss;
    oss << std::hex << std::uppercase << value;
    return oss.str();
}

int BaseConverter::hexToInt(const std::string& hex) const {
    std::string trimmed = strUtils_.trim(hex);
    if (trimmed.empty()) {
        throw std::invalid_argument("Empty string");
    }

    // Remove 0x prefix
    if (strUtils_.startsWith(trimmed, "0x") || strUtils_.startsWith(trimmed, "0X")) {
        trimmed = trimmed.substr(2);
    }

    int result;
    std::istringstream iss(trimmed);
    iss >> std::hex >> result;
    if (iss.fail()) {
        throw std::invalid_argument("Invalid hex string");
    }
    return result;
}

std::string BaseConverter::intToBinary(int value) const {
    if (value == 0) {
        return "0";
    }
    std::string result;
    bool negative = value < 0;
    unsigned int n = negative ? static_cast<unsigned int>(-value) : static_cast<unsigned int>(value);
    while (n > 0) {
        result = (n % 2 == 0 ? "0" : "1") + result;
        n /= 2;
    }
    return negative ? "-" + result : result;
}

int BaseConverter::binaryToInt(const std::string& binary) const {
    std::string trimmed = strUtils_.trim(binary);
    if (trimmed.empty()) {
        throw std::invalid_argument("Empty string");
    }

    // Remove 0b prefix
    if (strUtils_.startsWith(trimmed, "0b") || strUtils_.startsWith(trimmed, "0B")) {
        trimmed = trimmed.substr(2);
    }

    int result = 0;
    size_t start = 0;
    bool negative = false;
    if (trimmed[0] == '-') {
        negative = true;
        start = 1;
    }
    for (size_t i = start; i < trimmed.length(); i++) {
        if (trimmed[i] != '0' && trimmed[i] != '1') {
            throw std::invalid_argument("Invalid binary string");
        }
        result = result * 2 + (trimmed[i] - '0');
    }
    return negative ? -result : result;
}

std::string BaseConverter::intToOctal(int value) const {
    std::ostringstream oss;
    oss << std::oct << value;
    return oss.str();
}

int BaseConverter::octalToInt(const std::string& octal) const {
    std::string trimmed = strUtils_.trim(octal);
    if (trimmed.empty()) {
        throw std::invalid_argument("Empty string");
    }

    // Remove 0o prefix
    if (strUtils_.startsWith(trimmed, "0o") || strUtils_.startsWith(trimmed, "0O")) {
        trimmed = trimmed.substr(2);
    }

    int result;
    std::istringstream iss(trimmed);
    iss >> std::oct >> result;
    if (iss.fail()) {
        throw std::invalid_argument("Invalid octal string");
    }
    return result;
}

// ============== TemperatureConverter ==============

double TemperatureConverter::celsiusToFahrenheit(double celsius) const {
    return celsius * 9.0 / 5.0 + 32.0;
}

double TemperatureConverter::fahrenheitToCelsius(double fahrenheit) const {
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}

double TemperatureConverter::celsiusToKelvin(double celsius) const {
    if (celsius < -273.15) {
        throw std::invalid_argument("Temperature below absolute zero");
    }
    return celsius + 273.15;
}

double TemperatureConverter::kelvinToCelsius(double kelvin) const {
    if (kelvin < 0) {
        throw std::invalid_argument("Kelvin cannot be negative");
    }
    return kelvin - 273.15;
}

double TemperatureConverter::fahrenheitToKelvin(double fahrenheit) const {
    return celsiusToKelvin(fahrenheitToCelsius(fahrenheit));
}

double TemperatureConverter::kelvinToFahrenheit(double kelvin) const {
    return celsiusToFahrenheit(kelvinToCelsius(kelvin));
}

// ============== AngleConverter ==============

double AngleConverter::degreesToRadians(double degrees) const {
    return degrees * M_PI / 180.0;
}

double AngleConverter::radiansToDegrees(double radians) const {
    return radians * 180.0 / M_PI;
}

double AngleConverter::degreesToGradians(double degrees) const {
    return degrees * 10.0 / 9.0;
}

double AngleConverter::gradiansToDegrees(double gradians) const {
    return gradians * 9.0 / 10.0;
}

// ============== LengthConverter ==============

double LengthConverter::kmToMiles(double km) const {
    return km * 0.621371;
}

double LengthConverter::milesToKm(double miles) const {
    return miles * 1.60934;
}

double LengthConverter::metersToFeet(double meters) const {
    return meters * 3.28084;
}

double LengthConverter::feetToMeters(double feet) const {
    return feet / 3.28084;
}

double LengthConverter::cmToInches(double cm) const {
    return cm / 2.54;
}

double LengthConverter::inchesToCm(double inches) const {
    return inches * 2.54;
}

double LengthConverter::metersToYards(double meters) const {
    return meters * 1.09361;
}

double LengthConverter::yardsToMeters(double yards) const {
    return yards / 1.09361;
}

// ============== WeightConverter ==============

double WeightConverter::kgToPounds(double kg) const {
    return kg * 2.20462;
}

double WeightConverter::poundsToKg(double pounds) const {
    return pounds / 2.20462;
}

double WeightConverter::gramsToOunces(double grams) const {
    return grams / 28.3495;
}

double WeightConverter::ouncesToGrams(double ounces) const {
    return ounces * 28.3495;
}

double WeightConverter::kgToStones(double kg) const {
    return kg * 0.157473;
}

double WeightConverter::stonesToKg(double stones) const {
    return stones / 0.157473;
}

// ============== NumberFormatter ==============

std::string NumberFormatter::formatNumber(int value, int width) const {
    return strUtils_.padLeft(std::to_string(value), width, '0');
}

std::string NumberFormatter::formatCurrency(double value, const std::string& symbol) const {
    std::ostringstream oss;
    oss << symbol << std::fixed << std::setprecision(2) << value;
    return oss.str();
}

std::string NumberFormatter::formatPercent(double value, int decimals) const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(decimals) << (value * 100.0) << "%";
    return oss.str();
}

std::string NumberFormatter::formatScientific(double value, int precision) const {
    std::ostringstream oss;
    oss << std::scientific << std::setprecision(precision) << value;
    return oss.str();
}

}  // namespace convert
