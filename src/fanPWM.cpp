#include <Arduino.h>
#include <esp32-hal.h>
#include <esp32-hal-ledc.h>
#include "config.h"
#include "log.h"
#include "mqtt.h"
#include "tft.h"
#include <Preferences.h>

int pwm1 = 0;
int pwm2 = 0;
int pwm3 = 0;
int pwmInit1 = 0;
int pwmInit2 = 0;
int pwmInit3 = 0;
int pwmManual1 = 0;
int pwmManual2 = 0;
int pwmManual3 = 0;

void setPWMvalue(int channel, int pwm);

Preferences preferences;

// https://randomnerdtutorials.com/esp32-pwm-arduino-ide/
void initPWMfan(void)
{
  ledcSetup(PWMCHANNEL1, PWMFREQ, PWMRESOLUTION);
  ledcSetup(PWMCHANNEL2, PWMFREQ, PWMRESOLUTION);
  ledcSetup(PWMCHANNEL3, PWMFREQ, PWMRESOLUTION);
  ledcAttachPin(PWMPIN1, PWMCHANNEL1);
  ledcAttachPin(PWMPIN2, PWMCHANNEL2);
  ledcAttachPin(PWMPIN3, PWMCHANNEL3);
  //pinMode(PWMPIN2, OUTPUT_OPEN_DRAIN);

  preferences.begin("hiveMon", false);
  pwmInit1 = preferences.getInt("pwmI1", 256);
  pwmInit2 = preferences.getInt("pwmI2", 256);
  pwmInit3 = preferences.getInt("pwmI3", 256);
  pwmManual1 = preferences.getInt("pwmM1", 256); // Use 255 instead of 256 for 8-bit resolution max
  pwmManual2 = preferences.getInt("pwmM2", 256);
  pwmManual3 = preferences.getInt("pwmM3", 256);
  preferences.end();

  Log.printf("Reading preferences and setting values:\r\nPWM1 = %d PWM2 = %d PWM3 = %d\r\n", pwmInit1, pwmInit2, pwmInit3);
  
  setPWMvalue(PWMCHANNEL1, pwmInit1);
  setPWMvalue(PWMCHANNEL2, pwmInit2);
  setPWMvalue(PWMCHANNEL3, pwmInit3);

  Log.printf("  Fan PWM successfully initialized.\r\n");
}

void setPwmInit1(int pwm)
{
  pwm = (int)fmin(256, pwm);
  preferences.begin("hiveMon", false);
  preferences.putInt("pwmI1", pwm); // max 15 letters NameSpace
  preferences.end();
}

void setPwmInit2(int pwm)
{
  pwm = (int)fmin(256, pwm);
  preferences.begin("hiveMon", false);
  preferences.putInt("pwmI2", pwm); // max 15 letters NameSpace
  preferences.end();
}

void setPwmInit3(int pwm)
{
  pwm = (int)fmin(256, pwm);
  preferences.begin("hiveMon", false);
  preferences.putInt("pwmI3", pwm); // max 15 letters NameSpace
  preferences.end();
}

void setManual1(int pwm)
{
  pwm = (int)fmin(256, pwm);
  preferences.begin("hiveMon", false);
  preferences.putInt("pwmM1", pwm); // max 15 letters NameSpace
  preferences.end();
  pwmManual1 = pwm;
}

void setManual2(int pwm)
{
  pwm = (int)fmin(256, pwm);
  preferences.begin("hiveMon", false);
  preferences.putInt("pwmM2", pwm); // max 15 letters NameSpace
  preferences.end();
  pwmManual2 = pwm;
}

void setManual3(int pwm)
{
  pwm = (int)fmin(256, pwm);
  preferences.begin("hiveMon", false);
  preferences.putInt("pwmM3", pwm); // max 15 letters NameSpace
  preferences.end();
  pwmManual3 = pwm;
}

void setPWMvalue(int channel, int pwm)
{
  pwm = (int)fmin(256, pwm);
  if (ledcRead(channel) != pwm) {
    if (channel == PWMCHANNEL1)
      pwm1 = pwm;
    else if (channel == PWMCHANNEL2)
      pwm2 = pwm;
    else if (channel == PWMCHANNEL3)
      pwm3 = pwm;
    else {
      Log.printf("Invalid PWM channel specified.\r\n");
      return;
    }
  ledcWrite(channel, pwm);
  }
  // else Log.printf("No change in PWM channel %d.\r\n", channel);
}

int getPWMvalue(int channel)
{
  return ledcRead(channel);
}