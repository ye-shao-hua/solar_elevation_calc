#include "solarcalculator.h"

static bool isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int SolarCalculator::dayOfYear(int year, int month, int day) {
    static const int daysBeforeMonth[] = {
        0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334
    };
    int doy = daysBeforeMonth[month - 1] + day;
    if (month > 2 && isLeapYear(year))
        doy += 1;
    return doy;
}

double SolarCalculator::solarDeclination(int doy) {
    // δ = -23.45° × cos(360° × (N + 10) / 365)
    double angle = 360.0 * (doy + 10) / 365.0;
    return -23.45 * std::cos(toRadians(angle));
}

double SolarCalculator::equationOfTime(int doy) {
    // B = 360° × (N - 81) / 365
    double B = toRadians(360.0 * (doy - 81) / 365.0);
    // EoT = 9.87×sin(2B) - 7.53×cos(B) - 1.5×sin(B)  (minutes)
    return 9.87 * std::sin(2 * B)
         - 7.53 * std::cos(B)
         - 1.50 * std::sin(B);
}

SolarResult SolarCalculator::calculate(double longitude, double latitude,
                                       const DateTime &dt, double utcOffset) {
    int doy = dayOfYear(dt.year, dt.month, dt.day);

    double decl = solarDeclination(doy);
    double eot = equationOfTime(doy);

    // Convert wall-clock time to fractional hours
    double localHours = dt.hour + dt.minute / 60.0 + dt.second / 3600.0;

    // Time correction (minutes) → hours
    // TC = 4 × (L - 15 × UTC_offset) + EoT
    double tc = 4.0 * (longitude - 15.0 * utcOffset) + eot;

    // Local Solar Time (hours)
    double lst = localHours + tc / 60.0;

    // Hour angle: ω = 15° × (LST - 12)
    double ha = 15.0 * (lst - 12.0);

    double latRad = toRadians(latitude);
    double declRad = toRadians(decl);
    double haRad = toRadians(ha);

    // sin(α) = sin(φ)sin(δ) + cos(φ)cos(δ)cos(ω)
    double sinElev = std::sin(latRad) * std::sin(declRad)
                   + std::cos(latRad) * std::cos(declRad) * std::cos(haRad);
    double elevation = toDegrees(std::asin(sinElev));

    // Azimuth (from North, clockwise)
    double cosElev = std::cos(toRadians(elevation));
    double azimuth = 0.0;
    if (cosElev > 1e-9) {
        double sinAz = -std::cos(declRad) * std::sin(haRad) / cosElev;
        double cosAz = (std::sin(declRad) - std::sin(latRad) * sinElev)
                     / (std::cos(latRad) * cosElev);
        azimuth = toDegrees(std::atan2(sinAz, cosAz));
        if (azimuth < 0) azimuth += 360.0;
    }

    SolarResult result;
    result.elevation       = elevation;
    result.azimuth         = azimuth;
    result.declination     = decl;
    result.hourAngle       = ha;
    result.equationOfTime  = eot;
    return result;
}
