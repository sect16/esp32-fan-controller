extern int pwm1;
extern int pwm2;
extern int pwm3;
extern int pwmInit1;
extern int pwmInit2;
extern int pwmInit3;
extern int pwmManual1;
extern int pwmManual2;
extern int pwmManual3;

// Function to initialize the PWM fan
void initPWMfan();
void setPwmInit1(int pwm);
void setPwmInit2(int pwm);
void setPwmInit3(int pwm);
void setManual1(int pwm);
void setManual2(int pwm);
void setManual3(int pwm);

// Function to set the PWM value
// Input: an integer representing the PWM value, a boolean to force the update
void setPWMvalue(int channel, int pwm);
int getPWMvalue(int channel);