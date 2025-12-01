#include <bitset>
#include <cmath>
#include <iostream>
#include <string>

std::string ieee754(float value) {
  bool sign = value < 0;
  std::string signBit = sign ? "1" : "0";

  double absValue = std::abs(value);

  double integer_d = 0;
  double fraction = std::modf(absValue, &integer_d);
  std::cout << integer_d << " " << fraction << "\n";

  int integer = static_cast<int>(integer_d);

  int exponent = 0;
  int temp = integer;
  while (temp > 1) {
    temp >>= 1;
    exponent++;
  }
  int biased = 127 + exponent;

  std::string exponentBits = std::bitset<8>(biased).to_string();
  std::string mantissa = "";

  int remaining = integer - (1 << exponent);
  for (int i = exponent - 1; i >= 0; i--) {
    mantissa += ((remaining >> i) & 1) ? '1' : '0';
  }

  while (mantissa.size() < 23) {
    fraction *= 2;
    if (fraction >= 1.0) {
      mantissa += "1";
      fraction -= 1.0;
    } else {
      mantissa += "0";
    }
  }

  return signBit + exponentBits + mantissa;
}

int main() {
  float value = 35.0125f;
  std::string floatBits = ieee754(value);

  std::cout << "IEEE754:   " << floatBits << "\n";
  return 0;
}
