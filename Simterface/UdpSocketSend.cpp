#include "includes.h"
using namespace std;

UdpSocketSend::UdpSocketSend(QObject *parent) : QObject(parent){
    udpSocketSend = new QUdpSocket(this);

}

void UdpSocketSend::MessageBody(QByteArray DATAGRAM, QHostAddress DESTINE, int PORT, data_handler_16 ID, data_handler_64 VALUE){
    for(int i = 0; i<=18; i++){
        if(i < 2){
            DATAGRAM[i] = ID.array[i];
        }

        if(i >= 6 && i <= 13){
            DATAGRAM[i] = VALUE.array[i-6];
        }

        if(i == 18){
            udpSocketSend->writeDatagram(DATAGRAM, DESTINE, PORT);
        }
    }
    //Formato da mensagem
    /*datagram.resize(18);
    datagram[0] = 0x00;//Primeiro Byte do ID
    datagram[1] = 0x00;//Segundo Byte do ID
    datagram[2] = 0x00;//Não utilizado (offset de 4 bytes)
    datagram[3] = 0x00;//Não utilizado (offset de 4 bytes)
    datagram[4] = 0x00;//Não utilizado (offset de 4 bytes)
    datagram[5] = 0x00;//Não utilizado (offset de 4 bytes)
    datagram[6] = 0xFF;//Primeiro Byte do valor, deve ser interpretado como double
    datagram[7] = 0x00;
    datagram[8] = 0x00;
    datagram[9] = 0x00;
    datagram[10] = 0x00;
    datagram[11] = 0x00;
    datagram[12] = 0x3F;
    datagram[13] = 0x40;//Ultimo Byte do valor
    datagram[14] = 0x00;//Reservado
    datagram[15] = 0x00;//Reservado
    datagram[16] = 0x00;//Reservado
    datagram[17] = 0x00;//Reservado
    */
}

void UdpSocketSend::SendMessage(int carMode, QString IP, int Port){
    //Define variaveis relacionadas com a estrutura e endereço do pacote
    QByteArray datagram;
    QByteArray datagramString;
    QByteArray datagramCarModeId;
    QHostAddress destine(IP);
    quint16 port = Port;

    //Define as variaveis que serao enviadas
    data_handler_16 Id;
    data_handler_64 AEB;
    data_handler_64 LKA;
    data_handler_64 LCA;
    data_handler_64 ACC;
    data_handler_64 Turn_indicator;
    data_handler_64 Car_Height;
    data_handler_64 speed_acc;
    data_handler_64 emergency;
    data_handler_64 speed;
    data_handler_64 rpm;

    //data_handler_64 Car_Model;

    datagram.resize(18);

    switch(carMode){
        case 0 /*Sportivo*/:
            AEB._double = 0; //AEB
            LKA._double = 0; //LKA
            LCA._double = 0; //LCA
            ACC._double  = 0; //ACC
            Turn_indicator._double  = 0; //TURN_INDICATOR
            Car_Height._double = 0; //DISTANCE_FROM_CENTER_OF_LANE
            speed_acc._double = 0; //7
            emergency._double = 0; //ADAS_COMMS_EMERGENCY
            speed._double = 0; //SPEED
            rpm._double = 0; //RPM
            break;

        case 1 /*Fora de Estrada*/:
            AEB._double = 1; //AEB
            LKA._double = 1; //LKA
            LCA._double = 1; //LCA
            ACC._double  = 1; //ACC
            Turn_indicator._double  = 1; //TURN_INDICATOR
            Car_Height._double = 1; //DISTANCE_FROM_CENTER_OF_LANE
            speed_acc._double = 30; //7
            emergency._double = 1; //ADAS_COMMS_EMERGENCY
            speed._double = 30; //SPEED
            rpm._double = 3000; //RPM
            break;

        case 2 /*Ergonomico*/:
            AEB._double = 2; //AEB
            LKA._double = 2; //LKA
            LCA._double = 2; //LCA
            ACC._double  = 2; //ACC
            Turn_indicator._double  = 2; //TURN_INDICATOR
            Car_Height._double = 2; //DISTANCE_FROM_CENTER_OF_LANE
            speed_acc._double = 70; //7
            emergency._double = 2; //ADAS_COMMS_EMERGENCY
            speed._double = 70; //SPEED
            rpm._double = 6000; //RPM
            break;

        case 3 /*Ergonomico*/:
            AEB._double = 3; //AEB
            LKA._double = 3; //LKA
            LCA._double = 3; //LCA
            ACC._double  = 3; //ACC
            Turn_indicator._double  = 0; //TURN_INDICATOR
            Car_Height._double = 3; //DISTANCE_FROM_CENTER_OF_LANE
            speed_acc._double = 130; //7
            emergency._double = 3; //ADAS_COMMS_EMERGENCY
            speed._double = 110; //SPEED
            rpm._double = 7000; //RPM
            break;

        case 4 /*Ergonomico*/:
            AEB._double = 3; //AEB
            LKA._double = 0; //LKA
            LCA._double = 3; //LCA
            ACC._double  = 3; //ACC
            Turn_indicator._double  = 3; //TURN_INDICATOR
            Car_Height._double = 0; //DISTANCE_FROM_CENTER_OF_LANE
            speed_acc._double = 130; //7
            emergency._double = 0; //ADAS_COMMS_EMERGENCY
            speed._double = 129; //SPEED
            rpm._double = 8000; //RPM
            break;
    }

    //Envia a mensagem contendo o valor da velocidade maxima do tipo double
    Id._uint16 = 128; //128; //0 velocidade
    MessageBody(datagram, destine, port, Id, AEB);
    Id._uint16 = 129; //129; //3 rpm
    MessageBody(datagram, destine, port, Id, LKA);
    Id._uint16 = 130;
    MessageBody(datagram, destine, port, Id, LCA);
    Id._uint16 = 131;
    MessageBody(datagram, destine, port, Id, ACC);
    Id._uint16 = 132;
    MessageBody(datagram, destine, port, Id, Turn_indicator);
    Id._uint16 = 133;
    MessageBody(datagram, destine, port, Id, Car_Height);
    Id._uint16 = 134;
    MessageBody(datagram, destine, port, Id, speed_acc);
    Id._uint16 = 135;
    MessageBody(datagram, destine, port, Id, emergency);
    Id._uint16 = 0;
    MessageBody(datagram, destine, port, Id, speed);
    Id._uint16 = 3;
    MessageBody(datagram, destine, port, Id, rpm);

    /*
    datagramCarModeId.resize(2);
    datagramCarModeId[0] = (Id._uint16 >> 8) & 0xFF;  // byte alto
    datagramCarModeId[1] = Id._uint16 & 0xFF;
    datagramString = Car_Mode.toUtf8();
    datagramString = datagramCarModeId + datagramString;
    udpSocketSend->writeDatagram(datagramString, destine, port);
    */
    cout << "Mensagem Enviada!" << endl;
}
