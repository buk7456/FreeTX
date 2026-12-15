#ifndef _TEMPLATES_H_
#define _TEMPLATES_H_

void loadMixerTemplateBasic(uint8_t mixIdx);
void loadMixerTemplateElevon(uint8_t mixIdx);
void loadMixerTemplateVtail(uint8_t mixIdx);
void loadMixerTemplateDiffThrust(uint8_t mixIdx);

void loadSensorTemplateExtVolts(uint8_t telemIdx);
void loadSensorTemplateRSSI(uint8_t telemIdx);
void loadSensorTemplateLinkQuality(uint8_t telemIdx);
void loadSensorTemplateGNSS(uint8_t telemIdx);
void loadSensorTemplateGNSSDistance(uint8_t telemIdx);
void loadSensorTemplateGNSSSpeed(uint8_t telemIdx);
void loadSensorTemplateGNSSAGLAltitude(uint8_t telemIdx);
void loadSensorTemplateGNSSMSLAltitude(uint8_t telemIdx);

uint8_t getChannelIdx(char c);

int16_t getCellNominalVoltage(uint8_t id);
int16_t getCellLowVoltageThreshold(uint8_t id);

#endif
