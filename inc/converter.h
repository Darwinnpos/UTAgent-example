/**
 * converter.h - Type conversion utility classes
 */

#ifndef CONVERTER_H
#define CONVERTER_H

#include <string>
#include "string_utils.h"

namespace convert {

/**
 * StringConverter - Converts between strings and numeric types.
 */
class StringConverter {
public:
    StringConverter() = default;
    ~StringConverter() = default;

    int toInt(const std::string& str) const;
    double toDouble(const std::string& str) const;
    std::string fromInt(int value) const;
    std::string fromDouble(double value, int precision = 6) const;

private:
    strutil::StringUtils strUtils_;
};

/**
 * BaseConverter - Converts between number bases (hex, binary, octal).
 */
class BaseConverter {
public:
    BaseConverter() = default;
    ~BaseConverter() = default;

    // Hex conversion
    std::string intToHex(int value) const;
    int hexToInt(const std::string& hex) const;

    // Binary conversion
    std::string intToBinary(int value) const;
    int binaryToInt(const std::string& binary) const;

    // Octal conversion
    std::string intToOctal(int value) const;
    int octalToInt(const std::string& octal) const;

private:
    strutil::StringUtils strUtils_;
};

/**
 * TemperatureConverter - Converts between temperature units.
 */
class TemperatureConverter {
public:
    TemperatureConverter() = default;
    ~TemperatureConverter() = default;

    double celsiusToFahrenheit(double celsius) const;
    double fahrenheitToCelsius(double fahrenheit) const;
    double celsiusToKelvin(double celsius) const;
    double kelvinToCelsius(double kelvin) const;

    // Convenience methods
    double fahrenheitToKelvin(double fahrenheit) const;
    double kelvinToFahrenheit(double kelvin) const;
};

/**
 * AngleConverter - Converts between angle units.
 */
class AngleConverter {
public:
    AngleConverter() = default;
    ~AngleConverter() = default;

    double degreesToRadians(double degrees) const;
    double radiansToDegrees(double radians) const;

    // Additional conversions
    double degreesToGradians(double degrees) const;
    double gradiansToDegrees(double gradians) const;
};

/**
 * LengthConverter - Converts between length units.
 */
class LengthConverter {
public:
    LengthConverter() = default;
    ~LengthConverter() = default;

    double kmToMiles(double km) const;
    double milesToKm(double miles) const;
    double metersToFeet(double meters) const;
    double feetToMeters(double feet) const;
    double cmToInches(double cm) const;
    double inchesToCm(double inches) const;

    // Additional conversions
    double metersToYards(double meters) const;
    double yardsToMeters(double yards) const;
};

/**
 * WeightConverter - Converts between weight units.
 */
class WeightConverter {
public:
    WeightConverter() = default;
    ~WeightConverter() = default;

    double kgToPounds(double kg) const;
    double poundsToKg(double pounds) const;
    double gramsToOunces(double grams) const;
    double ouncesToGrams(double ounces) const;

    // Additional conversions
    double kgToStones(double kg) const;
    double stonesToKg(double stones) const;
};

/**
 * NumberFormatter - Formats numbers for display.
 */
class NumberFormatter {
public:
    NumberFormatter() = default;
    ~NumberFormatter() = default;

    std::string formatNumber(int value, int width) const;
    std::string formatCurrency(double value, const std::string& symbol = "$") const;
    std::string formatPercent(double value, int decimals = 1) const;
    std::string formatScientific(double value, int precision = 3) const;

private:
    strutil::StringUtils strUtils_;
};

/**
 * UnitConverter - Unified interface for all unit conversions.
 *
 * Combines all converters in one convenient class.
 */
class UnitConverter {
public:
    UnitConverter() = default;
    ~UnitConverter() = default;

    // Access individual converters
    const TemperatureConverter& temperature() const { return tempConverter_; }
    const AngleConverter& angle() const { return angleConverter_; }
    const LengthConverter& length() const { return lengthConverter_; }
    const WeightConverter& weight() const { return weightConverter_; }
    const BaseConverter& base() const { return baseConverter_; }
    const StringConverter& string() const { return stringConverter_; }
    const NumberFormatter& formatter() const { return numberFormatter_; }

private:
    TemperatureConverter tempConverter_;
    AngleConverter angleConverter_;
    LengthConverter lengthConverter_;
    WeightConverter weightConverter_;
    BaseConverter baseConverter_;
    StringConverter stringConverter_;
    NumberFormatter numberFormatter_;
};

}  // namespace convert

#endif  // CONVERTER_H
