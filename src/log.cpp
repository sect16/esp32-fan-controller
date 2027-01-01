#include <Arduino.h>
#include <esp32-hal-log.h>
#include "config.h"
#include "log.h"
#include "fanPWM.h"
#include "fanTacho.h"
#include "mqtt.h"

#if defined(useTelnetStream)
#include "TelnetStream.h"
#endif

extern int pwmManual1;
extern int pwmManual2;
extern int pwmManual3;

// https://www.learncpp.com/cpp-tutorial/class-code-and-header-files/

LogStreamClass::LogStreamClass(void) {
}

int LogStreamClass::read() {
  // return Serial.read();
  return -1;
}

int LogStreamClass::available() {
  // return Serial.available();
  return -1;
}

int LogStreamClass::peek() {
  // return Serial.peek();
  return -1;
}

#ifdef ESP32
void LogStreamClass::flush() {
  return;
}
#endif

size_t LogStreamClass::write(uint8_t val) {
  // return Serial.write(val);
  return -1;
}

size_t LogStreamClass::write(const uint8_t *buf, size_t size) {
  // return Serial.write(buf, size);
  return -1;
}

size_t LogStreamClass::printf(const char * format, ...) {
// https://stackoverflow.com/questions/3530771/passing-variable-arguments-to-another-function-that-accepts-a-variable-argument
// https://stackoverflow.com/questions/1056411/how-to-pass-variable-number-of-arguments-to-printf-sprintf

  size_t res;
  va_list args;
  va_start(args, format);

  // maximum number of characters in log message
  char buf[1000];
  vsnprintf(buf, sizeof(buf), format, args);

  // print out #1: Serial
  #if defined(useSerial)
  res = Serial.printf(MY_LOG_FORMAT("%s"), buf);
  #endif

  // print out #2: TelnetStream
  #if defined(useTelnetStream)
  res = TelnetStream.printf(MY_LOG_FORMAT("%s"), buf);
  #endif

  va_end(args);
  return res;
};

LogStreamClass Log;

void doLog(void) {
  Log.printf(
      "rpm1 = %d, rpm2 = %d, rpm3 = %d, pwm1 = %d, pwm2 = %d, pwm3 = %d manual1 = %s manual2 = %s manual3 = %s\r\n",
      rpm[0], rpm[1], rpm[2],
      getPWMvalue(PWMCHANNEL1), getPWMvalue(PWMCHANNEL2), getPWMvalue(PWMCHANNEL3),
      manual1 ? "true" : "false", manual2 ? "true" : "false", manual3 ? "true" : "false");
}
