//#include "udpSocket.h"
#include "includes.h"
using namespace std;
UdpSocket::UdpSocket(QObject *parent) : QObject(parent)
{
    this->qUdpSocket = nullptr;
    this->simterface = nullptr;
    this->udpMessage = nullptr;
    this->counter = 0;
    this->ip = UDP_IP;
    this->port = UDP_PORT;
}
// inicializa o socket
void UdpSocket::init(QString ipaddress)
{
#ifdef DEBUG
    cout << "IP: " << ipaddress.toStdString() << endl;
    cout << "PORT: " << this->port << endl;
#endif
    // create a QUDP socket
    this->qUdpSocket = new QUdpSocket(this);
    QHostAddress qHostAddress;
    // The most common way to use QUdpSocket class is
    // to bind to an address and port using bind()
    // bool QAbstractSocket::bind(const QHostAddress & address,
    // quint16 port = 0, BindMode mode = DefaultForPlatform)
    // qUdpSocket->bind(QHostAddress::LocalHost, UDP_PORT);
    qHostAddress.setAddress(ipaddress);
    qUdpSocket->bind(qHostAddress, this->port);
    connect(qUdpSocket, SIGNAL(readyRead()), this, SLOT(readyRead()));
}
void UdpSocket::release()
{
    delete this->qUdpSocket;
    this->qUdpSocket = nullptr;
}
// metodo executado a cada pacote UDP recebido no ip e porta configurados
// recebe e processa os dados que chegam via protocolo UDP
void UdpSocket::readyRead()
{
    // current date/time based on current system
    // time_t now = time(nullptr);
    struct timeval _timeval;
    gettimeofday(&_timeval, nullptr);
    // when data comes in
    QByteArray buffer;
    buffer.resize(qUdpSocket->pendingDatagramSize());
    QHostAddress sender;
    quint16 senderPort;
    // qint64 QUdpSocket::readDatagram(char * data, qint64 maxSize, QHostAddress * address = 0, quint16 * port = 0)
    // Receives a datagram no larger than maxSize bytes and stores it in data.
    // The sender's host address and port is stored in *address and *port (unless the pointers are 0).
    qUdpSocket->readDatagram(buffer.data(), buffer.size(), &sender, &senderPort);
    if(buffer.size() >= UDP_MESSAGE_LENGTH)
    {
        this->counter++;
        this->udpMessage->setSequence(this->counter);
        this->udpMessage->setLength(buffer.size());
        memcpy(this->udpMessage->getArray(), buffer, buffer.size());
        uint16 id;
        double value;
        union data_handler_8 _data_handler_8;
        union data_handler_16 _data_handler_16;
        union data_handler_32 _data_handler_32;
        union data_handler_64 _data_handler_64;
        union data_handler_96 _data_handler_96;
        memcpy(&id, this->udpMessage->getArray(), sizeof (id));
        this->udpMessage->setId(id);
        this->udpMessage->updateInfo();
#ifndef REVERSE
        memcpy(&value, &this->udpMessage->getArray()[UDP_MESSAGE_ADJUST_OFFSET + this->udpMessage->getByte_offset() + (this->udpMessage->getBit_offset() / 8)], sizeof (double));
        memcpy(&_data_handler_8, &this->udpMessage->getArray()[UDP_MESSAGE_ADJUST_OFFSET + this->udpMessage->getByte_offset() + (this->udpMessage->getBit_offset() / 8)], sizeof (data_handler_8));
        memcpy(&_data_handler_16, &this->udpMessage->getArray()[UDP_MESSAGE_ADJUST_OFFSET + this->udpMessage->getByte_offset() + (this->udpMessage->getBit_offset() / 8)], sizeof (data_handler_16));
        memcpy(&_data_handler_32, &this->udpMessage->getArray()[UDP_MESSAGE_ADJUST_OFFSET + this->udpMessage->getByte_offset() + (this->udpMessage->getBit_offset() / 8)], sizeof (data_handler_32));
        memcpy(&_data_handler_64, &this->udpMessage->getArray()[UDP_MESSAGE_ADJUST_OFFSET + this->udpMessage->getByte_offset() + (this->udpMessage->getBit_offset() / 8)], sizeof (data_handler_64));
        memcpy(&_data_handler_96, &this->udpMessage->getArray()[UDP_MESSAGE_ADJUST_OFFSET + this->udpMessage->getByte_offset() + (this->udpMessage->getBit_offset() / 8)], sizeof (data_handler_96));
#endif
#ifdef REVERSE
        // reverse copy
        77
            memcpy_reverse(&value, &this->udpMessage->getArray()[UDP_MESSAGE_ADJUST_OFFSET
                                                                 + this->udpMessage->getByte_offset() + (this->udpMessage->getBit_offset() / 8)], sizeof (double));
        memcpy_reverse(&_data_handler_8, &this->udpMessage-
                                             >getArray()[UDP_MESSAGE_ADJUST_OFFSET + this->udpMessage->getByte_offset() + (this->udpMessage-
                                                                                                                            >getBit_offset() / 8)], sizeof (data_handler_8));
        memcpy_reverse(&_data_handler_16, &this->udpMessage-
                                              >getArray()[UDP_MESSAGE_ADJUST_OFFSET + this->udpMessage->getByte_offset() + (this->udpMessage-
                                                                                                                             >getBit_offset() / 8)], sizeof (data_handler_16));
        memcpy_reverse(&_data_handler_32, &this->udpMessage-
                                              >getArray()[UDP_MESSAGE_ADJUST_OFFSET + this->udpMessage->getByte_offset() + (this->udpMessage-
                                                                                                                             >getBit_offset() / 8)], sizeof (data_handler_32));
        memcpy_reverse(&_data_handler_64, &this->udpMessage-
                                              >getArray()[UDP_MESSAGE_ADJUST_OFFSET + this->udpMessage->getByte_offset() + (this->udpMessage-
                                                                                                                             >getBit_offset() / 8)], sizeof (data_handler_64));
        memcpy_reverse(&_data_handler_96, &this->udpMessage-
                                              >getArray()[UDP_MESSAGE_ADJUST_OFFSET + this->udpMessage->getByte_offset() + (this->udpMessage-
                                                                                                                             >getBit_offset() / 8)], sizeof (data_handler_96));
#endif
        this->udpMessage->setValue(value);
        this->udpMessage->setData_handler_8(_data_handler_8);
        this->udpMessage->setData_handler_16(_data_handler_16);
        this->udpMessage->setData_handler_32(_data_handler_32);
        this->udpMessage->setData_handler_64(_data_handler_64);
        this->udpMessage->setData_handler_96(_data_handler_96);
#ifdef DEBUG
        this->udpMessage->print(_timeval);
#endif
#ifdef LOG
        this->udpMessage->log(_timeval);
#endif
        switch(this->udpMessage->getId())
        {
        case UDP_MESSAGE_ID_SPEED:
            this->simterface->setSpeed(this->udpMessage->getData_handler_64()._double);
            break;
        case UDP_MESSAGE_ID_RPM:
            this->simterface->setRpm(this->udpMessage->getData_handler_64()._double);
            break;
        case UDP_MESSAGE_ID_GEAR:
            this->simterface->setGear((int)this->udpMessage->getData_handler_64()._double);
            break;
        case UDP_MESSAGE_ID_LONGITUDINAL_ACCELERATION:
            this->simterface->setLongitudinal_acceleration(this->udpMessage->getData_handler_64()._double);
            break;
        case UDP_MESSAGE_ID_LATERAL_ACCELERATION:
            this->simterface->setLateral_acceleration(this->udpMessage->getData_handler_64()._double);
            break;
        case UDP_MESSAGE_ID_THROTTLE_PEDAL:
            this->simterface->setThrottle_pedal(this->udpMessage->getData_handler_64()._double);
            break;
        case UDP_MESSAGE_ID_BRAKE_PEDAL:
            this->simterface->setBrake_pedal(this->udpMessage->getData_handler_64()._double);
            break;
        default:
            break;
        }
#ifdef CSV
        this->simterface->csv(_timeval);
#endif
        this->simterface->update();
    }
    qDebug() << "Message from: " << sender.toString();
    qDebug() << "Message port: " << senderPort;
    qDebug() << "Message: " << buffer;
}
uint16 UdpSocket::getPort() const
{
    return port;
}
void UdpSocket::setPort(const uint16 &value)
{
    port = value;
}
QString UdpSocket::getIp() const
{
    return ip;
}
void UdpSocket::setIp(const QString &value)
{
    ip = value;
}
uint32 UdpSocket::getCounter() const
{
    return counter;
}
void UdpSocket::setCounter(const uint32 &value)
{
    counter = value;
}
UdpMessage *UdpSocket::getUdpMessage() const
{
    return udpMessage;
}
void UdpSocket::setUdpMessage(UdpMessage *value)
{
    udpMessage = value;
}
Simterface *UdpSocket::getSimterface() const
{
    return simterface;
}
void UdpSocket::setSimterface(Simterface *value)
{
    simterface = value;
}
