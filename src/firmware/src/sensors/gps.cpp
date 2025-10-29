#include "sensors/gps.h"

GPS::GPS() : gpsSerial(2), bufferIndex(0) {
    memset(&currentGPS, 0, sizeof(GPSData));
}

void GPS::init() {
    gpsSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RXD, GPS_TXD);
    delay(1000);

    gpsSerial.print("$PMTK220,1000*1F\r\n");
    delay(500);

    gpsSerial.print("$PMTK314,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0*28\r\n");
    delay(500);

    gpsSerial.print("$PMTK313,1*2E\r\n");
    delay(500);

    gpsSerial.print("$PMTK301,2*2E\r\n");
    delay(500);
}

void GPS::update() {
    while (gpsSerial.available()) {
        char c = gpsSerial.read();

        if (c == '$') {
            bufferIndex = 0;
            nmeaBuffer[bufferIndex++] = c;
        } else if (c == '\n') {
            nmeaBuffer[bufferIndex] = '\0';
            processNMEASentence(nmeaBuffer);
            bufferIndex = 0;
        } else if (bufferIndex < sizeof(nmeaBuffer) - 1) {
            nmeaBuffer[bufferIndex++] = c;
        }
    }
}

GPSData GPS::read() {
    update();
    return currentGPS;
}

void GPS::powerOff() {
    gpsSerial.print("$PMTK161,0*28\r\n");
    delay(100);
}

void GPS::powerOn() {
    gpsSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RXD, GPS_TXD);
    delay(100);
}

bool GPS::hasValidFix() {
    return currentGPS.valid && currentGPS.fix_quality > 0;
}

int GPS::parseCommaDelimited(char *string, char **fields, int maxFields) {
    int i = 0;
    fields[i++] = string;

    while ((i < maxFields) && (string = strchr(string, ','))) {
        *string = '\0';
        fields[i++] = ++string;
    }
    return --i;
}

float GPS::nmeaToDecimal(char* nmea_coord, char direction) {
    if (strlen(nmea_coord) == 0) return 0.0;

    float degrees = atof(nmea_coord) / 100.0;
    int deg_int = (int)degrees;
    float minutes = (degrees - deg_int) * 100.0;

    float result = deg_int + (minutes / 60.0);
    return (direction == 'S' || direction == 'W') ? -result : result;
}

bool GPS::parseGPGGA(char* sentence, GPSData* gps) {
    if (strncmp(sentence, "$GPGGA", 6) != 0 && strncmp(sentence, "$GNGGA", 6) != 0) {
        return false;
    }

    char* fields[15];
    int fieldCount = parseCommaDelimited(sentence, fields, 15);

    if (fieldCount < 14) return false;

    strncpy(gps->time, fields[1], sizeof(gps->time) - 1);

    gps->latitude = nmeaToDecimal(fields[2], fields[3][0]);
    gps->latDirection = fields[3][0];

    gps->longitude = nmeaToDecimal(fields[4], fields[5][0]);
    gps->lonDirection = fields[5][0];

    gps->fix_quality = atoi(fields[6]);
    gps->satellites = atoi(fields[7]);
    gps->altitude = atof(fields[9]);

    gps->valid = (gps->fix_quality > 0);
    return true;
}

bool GPS::parseGPRMC(char* sentence, GPSData* gps) {
    if (strncmp(sentence, "$GPRMC", 6) != 0 && strncmp(sentence, "$GNRMC", 6) != 0) {
        return false;
    }

    char* fields[13];
    int fieldCount = parseCommaDelimited(sentence, fields, 13);

    if (fieldCount < 12) return false;

    strncpy(gps->time, fields[1], sizeof(gps->time) - 1);
    gps->valid = (fields[2][0] == 'A');

    gps->latitude = nmeaToDecimal(fields[3], fields[4][0]);
    gps->latDirection = fields[4][0];

    gps->longitude = nmeaToDecimal(fields[5], fields[6][0]);
    gps->lonDirection = fields[6][0];

    gps->speed = atof(fields[7]);
    gps->course = atof(fields[8]);
    strncpy(gps->date, fields[9], sizeof(gps->date) - 1);

    return true;
}

void GPS::processNMEASentence(char* sentence) {
    if (parseGPGGA(sentence, &currentGPS) || parseGPRMC(sentence, &currentGPS)) {
    }
}