#pragma once


struct Calibration {
    float factor;
    long  offset;
};

struct StationConfig {
    Calibration sr25;  // spring rating in lbs
    Calibration sr75;  // spring rating in lbs
    Calibration sr125; // spring rating in lbs

    int motorDirection;
};

constexpr StationConfig station1 = {
    .sr25  = {20953.929687f, 2861},
    .sr75  = {21115.195312f, 2695},
    .sr125 = {20866.150390f, 2576},

    .motorDirection = 1,
};

constexpr StationConfig station2 = {
    .sr25  = {20103.732421f, 12775},
    .sr75  = {20275.972656f, 12690},
    .sr125 = {19750.478515f, 13210},

    .motorDirection = 1,
};

constexpr StationConfig station3 = { // is commented out ?
    .sr25  = {21703.878906f, 30803},
    .sr75  = {20592.607421f, 30940},
    .sr125 = {20836.853515f, 31386},

    .motorDirection = 1,
};

constexpr StationConfig station4 = {
    .sr25  = {19690.822265f, -16839},
    .sr75  = {20425.675781f, -16871},
    .sr125 = {20554.382812f, -16584},

    .motorDirection = 1,
};

constexpr StationConfig station5 = { // is commented out ?
    .sr25  = {21204.794921f, 19395},
    .sr75  = {20418.517578f, 20414},
    .sr125 = {20220.998046f, 20365},

    .motorDirection = 1,
};

constexpr StationConfig station6 = { // is commented out ?
    .sr25  = {21839.791015f, 15310},
    .sr75  = {20883.246093f, 15653},
    .sr125 = {20956.701171f, 15842},

    .motorDirection = 1,
};

constexpr StationConfig station7 = {
    .sr25  = {21069.427734f, 5215},
    .sr75  = {19770.488281f, 6163},
    .sr125 = {19626.435546f, 6228},

    .motorDirection = 1,
};

constexpr StationConfig station8 = {
    .sr25  = {21069.427734f, 5215},
    .sr75  = {19770.488281f, 6163},
    .sr125 = {19626.435546f, 6228},

    .motorDirection = -1,
};

constexpr auto& ACTIVE_STATION = station1;
constexpr Calibration ACTIVE_CALIBRATION = ACTIVE_STATION.sr75;
