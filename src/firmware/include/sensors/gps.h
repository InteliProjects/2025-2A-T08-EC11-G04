#pragma once

#include "Arduino.h"
#include "config.h"

struct GPSData {
    char time[12];
    char date[8];
    float latitude;
    char latDirection;
    float longitude;
    char lonDirection;
    int fix_quality;
    int satellites;
    float altitude;
    float speed;
    float course;
    bool valid;
};

class GPS {
private:
    HardwareSerial gpsSerial;
    char nmeaBuffer[128];
    int bufferIndex;
    GPSData currentGPS;

    int parseCommaDelimited(char *string, char **fields, int maxFields);
    float nmeaToDecimal(char* nmea_coord, char direction);
    bool parseGPGGA(char* sentence, GPSData* gps);
    bool parseGPRMC(char* sentence, GPSData* gps);
    void processNMEASentence(char* sentence);

public:
    GPS();
    void init();
    void update();
    GPSData read();
    void powerOff();
    void powerOn();
    bool hasValidFix();
};