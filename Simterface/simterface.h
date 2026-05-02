#pragma once
#ifndef SIMTERFACE_H
#define SIMTERFACE_H
//#include "utils.h"
#include "includes.h"
// limites inferior e superior para cada uma das informacoes exibidas no quadro
#define SPEED_MIN 0.0
#define SPEED_MAX 240.0
#define RPM_MIN 0.0
#define RPM_MAX 8000
#define GEAR_MIN 0.0
#define GEAR_MAX 9.0
#define LAT_ACC_MIN -1.50
#define LAT_ACC_MAX 1.50
#define LONG_ACC_MIN -1.50
#define LONG_ACC_MAX 1.50
#define THROTTLE_MIN 0.0
#define THROTTLE_MAX 100.0
#define BRAKE_MIN 0.0
#define BRAKE_MAX 100.0
// A classe simterface representa o objeto do quadro, do quadro de instrumentos propriamente dito.
// Essa classe possui todos os atributos do quadro ou quadro de instrumentos, atributos como
// velocidade, rpm, as acelerações lateral e longitudinal, marcha, percentual do acelerador e freio.
// A classe também implementa os métodos para manipulação segura desses atributos.
class Simterface
{
public:
    Simterface();
    void update();
    void csv(time_t now);
    void csv(struct timeval _timeval);
    double getSpeed() const;
    void setSpeed(const double &value);
    double getRpm() const;
    void setRpm(const double &value);
    char getGear() const;
    void setGear(const char &value);
    double getLongitudinal_acceleration() const;
    void setLongitudinal_acceleration(double value);
    double getLateral_acceleration() const;
    void setLateral_acceleration(double value);
    QObject *getObject() const;
    void setObject(QObject *value);
        double getThrottle_pedal() const;
    void setThrottle_pedal(double value);
    double getBrake_pedal() const;
    void setBrake_pedal(double value);
private:
    double speed;
    double rpm;
    // double gear;
    char gear;
    double longitudinal_acceleration;
    double lateral_acceleration;
    double throttle_pedal;
    double brake_pedal;
    QObject *object;
    QString csvFilePathName;
};
#endif // SIMTERFACE_H
