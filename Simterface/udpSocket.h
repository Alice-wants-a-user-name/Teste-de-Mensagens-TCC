#pragma once
#ifndef UDPSOCKET_H
#define UDPSOCKET_H
#include "includes.h"
#define UDP_IP "192.168.0.13"
#define UDP_PORT 25001
class UdpSocket : public QObject {
    Q_OBJECT
    public:
        explicit UdpSocket(QObject *parent = nullptr);
        // UdpSocket();
        void init(QString ipaddress);
        void release();

        Simterface *getSimterface() const;
        void setSimterface (Simterface *value);
        UdpMessage *getUdpMessage() const;
        void setUdpMessage (UdpMessage *value);
        uint32 getCounter() const;
        void setCounter (const uint32 &value);
        QString getIp() const;
        void setIp (const QString &value);
        uint16 getPort() const;
        void setPort (const uint16 &value);
    signals:
        public slots:
            void readyRead();

    private:
        QUdpSocket *qUdpSocket;
        Simterface *simterface;
        UdpMessage *udpMessage;
        uint32 counter;
        QString ip;
        uint16 port;
};
#endif // UDPSOCKET_H
