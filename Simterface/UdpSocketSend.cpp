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
    data_handler_64 Engine_Power;
    data_handler_64 Suspension_Damp;
    data_handler_64 Tire_Height;
    data_handler_64 Suspension_Stiffness;
    data_handler_64 Engine_MaxTorq;
    data_handler_64 Car_Height;
    data_handler_64 Car_Width;
    data_handler_64 Car_Mode;
    //data_handler_64 Car_Model;

    datagram.resize(18);

    switch(carMode){
        case 0 /*Sportivo*/:
            Engine_Power._double = 0; //AEB
            Suspension_Damp._double = 0; //LKA
            Tire_Height._double = 0; //LCA
            Suspension_Stiffness._double  = 0; //ACC
            Engine_MaxTorq._double  = 0; //TURN_INDICATOR
            Car_Height._double = -1; //DISTANCE_FROM_CENTER_OF_LANE
            Car_Width._double = 0; //7
            Car_Mode._double = 0; //ADAS_COMMS_EMERGENCY
            break;

        case 1 /*Fora de Estrada*/:
            Engine_Power._double = 30;
            Suspension_Damp._double = 2000;
            Tire_Height._double = 1;
            Suspension_Stiffness._double  = 1;
            Engine_MaxTorq._double  = 1;
            Car_Height._double = 0;
            Car_Width._double = 1;
            Car_Mode._double = 1;
            break;

        case 2 /*Ergonomico*/:
            Engine_Power._double = 90;
            Suspension_Damp._double = 4000;
            Tire_Height._double = 2;
            Suspension_Stiffness._double  = 2;
            Engine_MaxTorq._double  = 2;
            Car_Height._double = 1;
            Car_Width._double = 2;
            Car_Mode._double = 2;
            break;
        case 3 /*Ergonomico*/:
            Engine_Power._double = 240;
            Suspension_Damp._double = 8000;
            Tire_Height._double = 3;
            Suspension_Stiffness._double  = 3;
            Engine_MaxTorq._double  = 3;
            Car_Height._double = 2;
            Car_Width._double = 3;
            Car_Mode._double = 3;
            break;
    }

    //Envia a mensagem contendo o valor da velocidade maxima do tipo double
    Id._uint16 = 0;
    MessageBody(datagram, destine, port, Id, Engine_Power);
    Id._uint16 = 3;
    MessageBody(datagram, destine, port, Id, Suspension_Damp);
    Id._uint16 = 130;
    MessageBody(datagram, destine, port, Id, Tire_Height);
    Id._uint16 = 131;
    MessageBody(datagram, destine, port, Id, Suspension_Stiffness);
    Id._uint16 = 132;
    MessageBody(datagram, destine, port, Id, Engine_MaxTorq);
    Id._uint16 = 133;
    MessageBody(datagram, destine, port, Id, Car_Height);
    Id._uint16 = 134;
    MessageBody(datagram, destine, port, Id, Car_Width);
    Id._uint16 = 135;
    MessageBody(datagram, destine, port, Id, Car_Mode);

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
