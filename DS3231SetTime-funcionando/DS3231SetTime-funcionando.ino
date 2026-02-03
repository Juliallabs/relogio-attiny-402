#include <Wire.h>

#define DS3231_ADDR 0x68

// conversão decimal → BCD
uint8_t dec2bcd(uint8_t v) {
  return (v / 10 * 16) + (v % 10);
}

// "HH:MM:SS"
#define HOUR   ((__TIME__[0]-'0')*10 + (__TIME__[1]-'0'))
#define MINUTE ((__TIME__[3]-'0')*10 + (__TIME__[4]-'0'))
#define SECOND ((__TIME__[6]-'0')*10 + (__TIME__[7]-'0'))

// "Mmm dd yyyy"
#define DAY    ((__DATE__[4]-'0')*10 + (__DATE__[5]-'0'))
#define YEAR   ((__DATE__[9]-'0') + (__DATE__[8]-'0')*10)

// mês (bem compacto)
uint8_t getMonth() {
  char c = __DATE__[0];
  if (c == 'J' && __DATE__[1] == 'a') return 1;
  if (c == 'F') return 2;
  if (c == 'M' && __DATE__[2] == 'r') return 3;
  if (c == 'A' && __DATE__[1] == 'p') return 4;
  if (c == 'M') return 5;
  if (c == 'J' && __DATE__[2] == 'n') return 6;
  if (c == 'J') return 7;
  if (c == 'A') return 8;
  if (c == 'S') return 9;
  if (c == 'O') return 10;
  if (c == 'N') return 11;
  return 12;
}

void setup() {
  Wire.begin();

  Wire.beginTransmission(DS3231_ADDR);
  Wire.write(0x00);                 // registrador segundos
  Wire.write(dec2bcd(SECOND));
  Wire.write(dec2bcd(MINUTE));
  Wire.write(dec2bcd(HOUR));
  Wire.write(dec2bcd(1));           // dia da semana (qualquer valor válido)
  Wire.write(dec2bcd(DAY));
  Wire.write(dec2bcd(getMonth()));
  Wire.write(dec2bcd(YEAR));        // apenas os dois últimos dígitos
  Wire.endTransmission();
}

void loop() {
  // nada aqui
}
