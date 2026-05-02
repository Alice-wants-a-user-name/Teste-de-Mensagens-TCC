#pragma once
#ifndef UDPMESSAGE_H
#define UDPMESSAGE_H
//#include "utils.h"
#include "includes.h"
#define UDP_MESSAGE_LENGTH 0x12 // 18
#define UDP_MESSAGE_BYTE_OFFSET 0x04 // 0x00 // 0 bytes offset
#define UDP_MESSAGE_BIT_OFFSET 0x00 // 0x20 // 32 bits offset
#ifndef REVERSE
#define UDP_MESSAGE_ADJUST_OFFSET 0x02
#endif
#ifdef REVERSE
#define UDP_MESSAGE_ADJUST_OFFSET 0x00
#endif
// definicao dos ids das mensagens enviadas pelo simulador, mensagens criadas/configuradas para esse projeto
//#define UDP_MESSAGE_ID 0xFF
#define UDP_MESSAGE_ID_SPEED 0x00
#define UDP_MESSAGE_ID_LATERAL_ACCELERATION 0x01
#define UDP_MESSAGE_ID_LONGITUDINAL_ACCELERATION 0x02
#define UDP_MESSAGE_ID_RPM 0x03
#define UDP_MESSAGE_ID_GEAR 0x04
#define UDP_MESSAGE_ID_THROTTLE_PEDAL 0x05
#define UDP_MESSAGE_ID_BRAKE_PEDAL 0x06
#define UDP_MESSAGE_INFO_UNKNOWN "UNKNOWN"
#define UDP_MESSAGE_INFO_SPEED "SPEED"
#define UDP_MESSAGE_INFO_RPM "RPM"
#define UDP_MESSAGE_INFO_GEAR "GEAR"
#define UDP_MESSAGE_INFO_LONGITUDINAL_ACCELERATION "LONGITUDINAL_ACCELERATION"
#define UDP_MESSAGE_INFO_LATERAL_ACCELERATION "LATERAL_ACCELERATION"
#define UDP_MESSAGE_INFO_THROTTLE_PEDAL "THROTTLE_PEDAL"
#define UDP_MESSAGE_INFO_BRAKE_PEDAL "BRAKE_PEDAL"

typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned int uint32;
typedef unsigned long long int uint64;
typedef signed char sint8;
typedef signed short sint16;
typedef signed int sint32;
typedef signed long long int sint64;


//#define UDP_MESSAGE_INFO_SIZE 0x40 // 64
// A classe UdpMessage define o protocolo, a estrutura das mensagens UDP enviadas pelo simulador
class UdpMessage
{
public:
    UdpMessage();
    void updateInfo();
    void print(struct timeval _timeval);
    void log(struct timeval _timeval);
    uint8 *getArray() const;
    void setArray(uint8 *value);
    uint32 getLength() const;
    void setLength(const uint32 &value);
    uint32 getByte_offset() const;
    void setByte_offset(const uint32 &value);
    uint32 getBit_offset() const;
    void setBit_offset(const uint32 &value);
    uint16 getId() const;
    void setId(const uint16 &value);
    QString getInfo() const;
    void setInfo(const QString &value);
    uint32 getSequence() const;
    void setSequence(const uint32 &value);
    data_handler_8 getData_handler_8() const;
    void setData_handler_8(const data_handler_8 &data_handler_8);
    data_handler_16 getData_handler_16() const;
    void setData_handler_16(const data_handler_16 &data_handler_16);
    data_handler_32 getData_handler_32() const;
    void setData_handler_32(const data_handler_32 &data_handler_32);
    data_handler_64 getData_handler_64() const;
    void setData_handler_64(const data_handler_64 &data_handler_64);
    data_handler_96 getData_handler_96() const;
    void setData_handler_96(const data_handler_96 &data_handler_96);
    QString getLogFilePathName() const;
    void setLogFilePathName(const QString &value);
    double getValue() const;
    void setValue(double value);
private:
    uint8 *array;
    uint32 length;
    uint32 byte_offset;
    uint32 bit_offset;
    uint16 id;
    QString info;
    double value;
    uint32 sequence;
    QString logFilePathName;
    union data_handler_8 _data_handler_8;
    union data_handler_16 _data_handler_16;
    union data_handler_32 _data_handler_32;
    union data_handler_64 _data_handler_64;
    union data_handler_96 _data_handler_96;
};
#endif // UDPMESSAGE_H
