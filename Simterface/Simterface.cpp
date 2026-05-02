// A classe simterface representa o objeto do quadro, do quadro de instrumentos propriamente dito.
// Essa classe possui todos os atributos do quadro ou quadro de instrumentos, atributos como
// velocidade, rpm, as aceleracoes lateral e longitudinal, marcha, percentual do acelerador e freio.
// A classe tambem implementa os metodos para manipulacao segura desses atributos.
//#include "simterface.h"
#include "includes.h"
using namespace std;
// Construtor da classe Simterface
Simterface::Simterface(){
    this->speed = 0.0;
    this->rpm = 0.0;
    // this->gear = 'N';
    this->gear = 0;
    this->longitudinal_acceleration = 0.0;
    this->lateral_acceleration = 0.0;
    object = nullptr;
    csvFilePathName = "";
}
// Atualiza informacoes na interface grafica
// Atualiza informacoes na tela
void Simterface::update(){
    qreal cosine, sine;
    // calcula o seno e cosseno do angulo formado pelos vetores aceleracao lateral e longitudinal
    // utilizado para calculo da posicao da esfera no grafico que representa as aceleracoes
    cosine = qAbs(this->lateral_acceleration) / qSqrt((this->lateral_acceleration * this->lateral_acceleration) + (this->longitudinal_acceleration * this->longitudinal_acceleration));
    sine = qAbs(this->longitudinal_acceleration) / qSqrt((this->longitudinal_acceleration * this->longitudinal_acceleration) + (this->lateral_acceleration * this->lateral_acceleration));
    // Atualiza propriamente as informacoes na interface grafica
    QQmlProperty::write(this->object, "speed", this->speed);
    QQmlProperty::write(this->object, "rpm", this->rpm);
    if(this->gear == 0){
        QQmlProperty::write(this->object, "gear", "N");
    }
    else{
        QQmlProperty::write(this->object, "gear", this->gear);
    }
    QQmlProperty::write(this->object, "cosine", cosine);
    QQmlProperty::write(this->object, "sine", sine);
    QQmlProperty::write(this->object, "lateral_acceleration", this->lateral_acceleration);
    QQmlProperty::write(this->object, "longitudinal_acceleration", this->longitudinal_acceleration);
    QQmlProperty::write(this->object, "throttle_pedal", this->throttle_pedal);
    QQmlProperty::write(this->object, "brake_pedal", this->brake_pedal);

#ifdef DEBUG
        // Imprime informacoes na saida padrão
        // Usado apenas para debug e testes
        cout << "simterface: " << endl;
        cout << "property speed: " << dec << QQmlProperty::read(object, "speed").toDouble() << endl;
        cout << "property rpm: " << dec << QQmlProperty::read(object, "rpm").toDouble() << endl;
        cout << "property gear: " << dec << QQmlProperty::read(object, "gear").toInt() << endl;
        cout << "property sine: " << dec << QQmlProperty::read(object, "sine").toInt() << endl;
        cout << "property cosine: " << dec << QQmlProperty::read(object, "cosine").toInt() << endl;
        cout << "property lateral acceleration: " << dec << QQmlProperty::read(object, "lateral_acceleration").toDouble() << endl;
        cout << "property longitudinal acceleration: " << dec << QQmlProperty::read(object, "longitudinal_acceleration").toDouble() << endl;
        cout << "property throttle pedal: " << dec << QQmlProperty::read(object, "throttle_pedal").toDouble() << endl;
        cout << "property brake pedal: " << dec << QQmlProperty::read(object, "brake_pedal").toDouble() << endl;
#endif
}
// Escreve arquivo em formato .csv
void Simterface::csv(struct timeval _timeval){
    #ifndef CSV
        return;
    #endif
    // processa data e hora para serem usadas no nome do arquivo
    time_t _time_t = _timeval.tv_sec;

    // cout << "Number of seconds since January 1, 1970 is:: " << _time_t << endl;
    tm *ltm = localtime(&_time_t);

    // variavel de controle, o cabecalho (primeira linha) do arquivo .csv e escrito apenas uma unica vez, quando o arquivo e criado
    bool header = false;

    // cria e inicializa uma string com o nome do arquivo, e com base na data e hora
    if(this->csvFilePathName.compare("") == 0){
        this->csvFilePathName = "csv/csv_";
        this->csvFilePathName.append(QString::number(1900 + ltm->tm_year));

        if((0 + ltm->tm_mon) < 10) this->csvFilePathName.append("0");
        this->csvFilePathName.append(QString::number(1 + ltm->tm_mon));

        if((0 + ltm->tm_mday) < 10) this->csvFilePathName.append("0");
        this->csvFilePathName.append(QString::number(ltm->tm_mday));
        this->csvFilePathName.append("_");

        if((0 + ltm->tm_hour) < 10) this->csvFilePathName.append("0");
        this->csvFilePathName.append(QString::number(0 + ltm->tm_hour));

        if((0 + ltm->tm_min) < 10) this->csvFilePathName.append("0");
        this->csvFilePathName.append(QString::number(0 + ltm->tm_min));

        if((0 + ltm->tm_sec) < 10) this->csvFilePathName.append("0");
        this->csvFilePathName.append(QString::number(ltm->tm_sec));
        this->csvFilePathName.append(".csv");
        header = true;
    }
    // declara e inicializa uma string com data e hora em que um determinado
    // evento/registro esta sendo inserido/escrito no arquivo
    QString qStringDate = "", qStringTime = "";
    qStringDate.append(QString::number(1900 + ltm->tm_year));

    // qStringDate.append("-");
    qStringDate.append("/");

    if((1 + ltm->tm_mon) < 10) qStringDate.append("0");
    qStringDate.append(QString::number(1 + ltm->tm_mon));

    // qStringDate.append("-");
    qStringDate.append("/");

    if(ltm->tm_mday < 10) qStringDate.append("0");
    qStringDate.append(QString::number(ltm->tm_mday));

    if((0 + ltm->tm_hour) < 10) qStringTime.append("0");
    qStringTime.append(QString::number(0 + ltm->tm_hour));
    qStringTime.append(":");

    if((0 + ltm->tm_min) < 10) qStringTime.append("0");
    qStringTime.append(QString::number(0 + ltm->tm_min));
    qStringTime.append(":");

    if((0 + ltm->tm_sec) < 10) qStringTime.append("0");
    qStringTime.append(QString::number(ltm->tm_sec));
    qStringTime.append(".");

    if(_timeval.tv_usec < 10){
        qStringTime.append("00000");
    }

    else if(_timeval.tv_usec < 100){
        qStringTime.append("0000");
    }

    else if(_timeval.tv_usec < 1000){
        qStringTime.append("000");
    }

    else if(_timeval.tv_usec < 10000){
        qStringTime.append("00");
    }

    else if(_timeval.tv_usec < 100000){
        qStringTime.append("0");
    }

    qStringTime.append(QString::number(_timeval.tv_usec));
    // escreve propriamente os dados no arquivo
    ofstream out(this->csvFilePathName.toStdString(), ios_base::app);
    if(header){
        out << "date,";
        out << "time,";
        out << "speed,";
        out << "rpm,";
        out << "gear,";
        out << "lateral_acceleration,";
        out << "longitudinal_acceleration,";
        out << "throttle_pedal,";
        out << "brake_pedal,";
        out << endl;
    }
    out << qStringDate.toStdString() << ",";
    out << qStringTime.toStdString() << ",";
    out << dec << this->speed << ",";
    out << dec << this->rpm << ",";
    out << dec << (double)this->gear << ",";
    out << dec << this->lateral_acceleration << ",";
    out << dec << this->longitudinal_acceleration << ",";
    out << dec << this->throttle_pedal << ",";
    out << dec << this->brake_pedal << ",";
    out << endl;
    // fecha o arquivo
    out.close();
}

double Simterface::getSpeed() const{
    return speed;
}

void Simterface::setSpeed(const double &value)
{
    if(value < SPEED_MIN){
        speed = SPEED_MIN;
    }

    else if(value > SPEED_MAX){
        speed = SPEED_MAX;
    }

    else{
        speed = value;
    }
}

double Simterface::getRpm() const{
    return rpm;
}

void Simterface::setRpm(const double &value){
    if(value < RPM_MIN){
        rpm = RPM_MIN;
    }

    else if(value > RPM_MAX){
        rpm = RPM_MAX;
    }

    else{
        rpm = value;
    }
}

char Simterface::getGear() const{
    return gear;
}

void Simterface::setGear(const char &value)
{
    if(value < GEAR_MIN){
        gear = GEAR_MIN;
    }

    else if(value > GEAR_MAX){
        gear = GEAR_MAX;
    }

    else{
        gear = value;
    }
}

double Simterface::getLongitudinal_acceleration() const{
    return longitudinal_acceleration;
}

void Simterface::setLongitudinal_acceleration(double value)
{
    if(value < LONG_ACC_MIN)
    {
        longitudinal_acceleration = LONG_ACC_MIN;
    } else if(value > LONG_ACC_MAX)
    {
        longitudinal_acceleration = LONG_ACC_MAX;
    } else
    {
        longitudinal_acceleration = value;
    }
}

double Simterface::getLateral_acceleration() const{
    return lateral_acceleration;
}

void Simterface::setLateral_acceleration(double value){
    if(value < LAT_ACC_MIN){
            lateral_acceleration = LAT_ACC_MIN;

    }
    else if(value > LAT_ACC_MAX){
        lateral_acceleration = LAT_ACC_MAX;
    }
    else{
        lateral_acceleration = value;
    }
}

QObject *Simterface::getObject() const{
    return object;
}

void Simterface::setObject(QObject *value){
    object = value;
}

double Simterface::getThrottle_pedal() const {
    return throttle_pedal;
}

void Simterface::setThrottle_pedal(double value){
    if(value < THROTTLE_MIN){
        throttle_pedal = THROTTLE_MIN;
    }

    else if(value > THROTTLE_MAX){
        throttle_pedal = THROTTLE_MAX;

    }

    else{
        throttle_pedal = value;
    }
}

double Simterface::getBrake_pedal() const{
    return brake_pedal;
}

void Simterface::setBrake_pedal (double value){
    if(value < BRAKE_MIN){
        brake_pedal = BRAKE_MIN;
    }

    else if(value > BRAKE_MAX){
        brake_pedal = BRAKE_MAX;
    }

    else{
        brake_pedal = value;
    }
}
