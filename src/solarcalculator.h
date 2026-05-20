#ifndef SOLARCALCULATOR_H
#define SOLARCALCULATOR_H

#define _USE_MATH_DEFINES
#include <cmath>
#include <ctime>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

struct SolarResult {
    double elevation;       // degrees, positive = above horizon
    double azimuth;         // degrees, 0=North, clockwise
    double declination;     // degrees
    double hourAngle;       // degrees
    double equationOfTime;  // minutes
};

struct DateTime {
    int year, month, day;
    int hour, minute, second;
};

class SolarCalculator {
public:
    // longitude: +east, latitude: +north; utcOffset in hours
    static SolarResult calculate(double longitude, double latitude,
                                 const DateTime &dt, double utcOffset);

private:
    static double toRadians(double deg) { return deg * M_PI / 180.0; }
    static double toDegrees(double rad) { return rad * 180.0 / M_PI; }
    static int dayOfYear(int year, int month, int day);
    static double solarDeclination(int doy);
    static double equationOfTime(int doy);
};

#endif // SOLARCALCULATOR_H
