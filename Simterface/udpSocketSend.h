#ifndef UDPSOCKETSEND_H
#define UDPSOCKETSEND_H

#include <includes.h>
#define UDP_PORT_SEND 25000

class UdpSocketSend : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QUdpSocket* udpSocketSend;
    public:
        explicit UdpSocketSend(QObject *parent = nullptr);
        Q_INVOKABLE void SendMessage(int carMode, QString IP, int Port);
        void MessageBody(QByteArray DATAGRAM, QHostAddress DESTINE, int PORT, data_handler_16 ID, data_handler_64 VALUE);
    //signals:
        //public slots:
        //    void readyRead();

    //private:

};
#endif // UDPSOCKETSEND_H
