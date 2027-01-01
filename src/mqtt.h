#ifdef useMQTT
void mqtt_setup(void);
void mqtt_loop(void);

bool mqtt_publish_tele2(void);
bool mqtt_publish_tele3(void);
bool mqtt_publish_tele4(void);

bool mqtt_publish_stat_pwmManual1();
bool mqtt_publish_stat_pwmManual2();
bool mqtt_publish_stat_pwmManual3();
bool mqtt_publish_stat_pwmInit1();
bool mqtt_publish_stat_pwmInit2();
bool mqtt_publish_stat_pwmInit3();
void cmndTimeoutAction(void);

#ifdef useShutdownButton
bool mqtt_publish_shutdown();
#endif
#ifdef useHomeassistantMQTTDiscovery
/* Sets the start of the timer until HA discovery is sent.
   It will be waited WAITAFTERHAISONLINEUNTILDISCOVERYWILLBESENT ms before the discovery is sent.
   0: discovery will not be sent
   >0: discovery will be sent as soon as "WAITAFTERHAISONLINEUNTILDISCOVERYWILLBESENT" ms are over
*/
extern unsigned long timerStartForHAdiscovery;
extern unsigned long lastCmnd;
extern bool manual1;
extern bool manual2;
extern bool manual3;
bool mqtt_publish_hass_discovery();
#endif
#endif