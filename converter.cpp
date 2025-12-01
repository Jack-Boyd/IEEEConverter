#include <cmath>
#include <cstdint>
#include <iostream>
#include <string>

template <typename T> struct IEEE754Traits;

template <> struct IEEE754Traits<float> {
  using UIntType = uint32_t;
  static constexpr int ExponentBits = 8;
  static constexpr int MantissaBits = 23;
  static constexpr int Bias = 127;
};

template <> struct IEEE754Traits<double> {
  using UIntType = uint64_t;
  static constexpr int ExponentBits = 11;
  static constexpr int MantissaBits = 52;
  static constexpr int Bias = 1023;
};

template <typename T> std::string ieee754(T value) {
  using Traits = IEEE754Traits<T>;
  using UIntType = typename Traits::UIntType;

  bool sign = value < 0;
  std::string signBit = sign ? "1" : "0";

  if (value == 0.0) {
    return signBit +
           std::string(Traits::ExponentBits + Traits::MantissaBits, '0');
  }
  if (std::isinf(value)) {
    return signBit + std::string(Traits::ExponentBits, '1') +
           std::string(Traits::MantissaBits, '0');
  }
  if (std::isnan(value)) {
    return "0" + std::string(Traits::ExponentBits, '1') + "1" +
           std::string(Traits::MantissaBits - 1, '0');
  }

  T absValue = std::abs(value);
  int exponent = 0;

  int integer = 0;
  T normFraction = std::frexp(absValue, &integer);

  exponent = integer - 1;
  unsigned long biased = Traits::Bias + exponent;
  std::string exponentBits;

  for (int i = Traits::ExponentBits - 1; i >= 0; i--) {
    exponentBits += ((biased >> i) & 1) ? '1' : '0';
  }
  normFraction *= 2.0;
  normFraction -= 1.0;
  std::string mantissa = "";

  int remaining = integer - (1 << exponent);
  for (int i = exponent - 1; i >= 0; i--) {
    mantissa += ((remaining >> i) & 1) ? '1' : '0';
  }

  for (int i = 0; i < Traits::MantissaBits; ++i) {
    normFraction *= 2;
    if (normFraction >= 1.0) {
      mantissa += "1";
      normFraction -= 1.0;
    } else {
      mantissa += "0";
    }
  }

  return signBit + exponentBits + mantissa;
}

int main() {
  float fValue = 35.0125f;
  std::string floatBits = ieee754(fValue);

  double dValue = 35.0125;
  std::string doubleBits = ieee754(dValue);

  std::cout << "IEEE754:   " << floatBits << "\n";
  std::cout << "IEEE754:   " << doubleBits << "\n";
  return 0;
}
