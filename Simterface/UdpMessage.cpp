// A classe UdpMessage define o protocolo, a estrutura das mensagens UDP enviadas pelo simulador
//#include "udpMessage.h"
#include "includes.h"
using namespace std;
UdpMessage::UdpMessage()
{
    this->array = (uint8*)malloc(UDP_MESSAGE_LENGTH * sizeof (uint8));
    memset(this->array, 0x00, UDP_MESSAGE_LENGTH * sizeof (uint8));
    this->length = UDP_MESSAGE_LENGTH;
    this->byte_offset = UDP_MESSAGE_BYTE_OFFSET;
    this->bit_offset = UDP_MESSAGE_BIT_OFFSET;
    this->id = 0;
    this->info = "";
    this->value = 0.0;
    this->sequence = 0;
    this->logFilePathName = "";
    memset(_data_handler_8.array, 0x00, sizeof (union data_handler_8));
    memset(_data_handler_16.array, 0x00, sizeof (union data_handler_16));
    memset(_data_handler_32.array, 0x00, sizeof (union data_handler_32));
    memset(_data_handler_64.array, 0x00, sizeof (union data_handler_64));
    memset(_data_handler_96.array, 0x00, sizeof (union data_handler_96));
}
uint8 *UdpMessage::getArray() const
{
    return array;
}
void UdpMessage::setArray(uint8 *value)
{
    array = value;
}
uint32 UdpMessage::getLength() const
{
    return length;
}
void UdpMessage::setLength(const uint32 &value)
{
    length = value;
}
uint32 UdpMessage::getByte_offset() const
{
    return byte_offset;
}
void UdpMessage::setByte_offset(const uint32 &value)
{

        byte_offset = value;
}
uint32 UdpMessage::getBit_offset() const
{
    return bit_offset;
}
void UdpMessage::setBit_offset(const uint32 &value)
{
    bit_offset = value;
}
uint16 UdpMessage::getId() const
{
    return id;
}
void UdpMessage::setId(const uint16 &value)
{
    id = value;
    // updateInfo();
}
QString UdpMessage::getInfo() const
{
    return info;
}
void UdpMessage::setInfo(const QString &value)
{
    info = value;
}
void UdpMessage::updateInfo()
{
    switch (this->id) {
    case UDP_MESSAGE_ID_SPEED:
        this->info = UDP_MESSAGE_INFO_SPEED;
        break;
    case UDP_MESSAGE_ID_RPM:
        this->info = UDP_MESSAGE_INFO_RPM;
        break;
    case UDP_MESSAGE_ID_GEAR:
        this->info = UDP_MESSAGE_INFO_GEAR;
        break;
    case UDP_MESSAGE_ID_LONGITUDINAL_ACCELERATION:
        this->info = UDP_MESSAGE_INFO_LONGITUDINAL_ACCELERATION;
        break;
    case UDP_MESSAGE_ID_LATERAL_ACCELERATION:
        this->info = UDP_MESSAGE_INFO_LATERAL_ACCELERATION;
        break;
    case UDP_MESSAGE_ID_THROTTLE_PEDAL:
        this->info = UDP_MESSAGE_INFO_THROTTLE_PEDAL;
        break;
    case UDP_MESSAGE_ID_BRAKE_PEDAL:
        this->info = UDP_MESSAGE_INFO_BRAKE_PEDAL;
        break;

            default:
                      this->info = UDP_MESSAGE_INFO_UNKNOWN;
        break;
    }
}
void UdpMessage::print(struct timeval _timeval)
{
#ifndef DEBUG
    return;
#endif
    // current date/time based on current system
    // time_t now = time(nullptr);
    time_t _time_t = _timeval.tv_sec;
    tm *ltm = localtime(&_time_t);
    QString qString = "";
    qString.append(QString::number(1900 + ltm->tm_year));
    qString.append("/");
    if((1 + ltm->tm_mon) < 10) qString.append("0");
    qString.append(QString::number(1 + ltm->tm_mon));
    qString.append("/");
    if(ltm->tm_mday < 10) qString.append("0");
    qString.append(QString::number(ltm->tm_mday));
    qString.append(" ");
    if((0 + ltm->tm_hour) < 10) qString.append("0");
    qString.append(QString::number(0 + ltm->tm_hour));
    qString.append(":");
    if((0 + ltm->tm_min) < 10) qString.append("0");
    qString.append(QString::number(0 + ltm->tm_min));
    qString.append(":");
    if((0 + ltm->tm_sec) < 10) qString.append("0");
    qString.append(QString::number(ltm->tm_sec));
    qString.append(".");
    if(_timeval.tv_usec < 10)
    {
        qString.append("00000");
    } else if(_timeval.tv_usec < 100)
    {
        qString.append("0000");
    } else if(_timeval.tv_usec < 1000)
    {
        qString.append("000");
    } else if(_timeval.tv_usec < 10000)
    {
        qString.append("00");
    } else if(_timeval.tv_usec < 100000)
    {
        qString.append("0");
    }
    qString.append(QString::number(_timeval.tv_usec));
    cout << endl;
    cout << "New Message..." << endl;

        cout << "Date Time: " << qString.toStdString() << endl;
    cout << "Sequence: " << dec << this->sequence << endl;
    cout << "Id: " << dec << this->id << endl;
    cout << "Info: " << this->info.toStdString() << endl;
    cout << "Value: " << dec << this->value << endl;
    cout << "Array: ";
    for(uint32 i = 0; i < this->length; i++)
    {
        if(this->array[i] < 0x10)
        {
            cout << "0x0" << hex << (int)this->array[i] << " ";
        } else
        {
            cout << "0x" << hex << (int)this->array[i] << " ";
        }
    }
    cout << endl;
    cout << "_data_handler_8._uint8: " << dec << (uint32)this->_data_handler_8._uint8 << endl;
    cout << "_data_handler_16._uint16: " << dec << (uint32)this->_data_handler_16._uint16 << endl;
    cout << "_data_handler_32._uint32: " << dec << (uint32)this->_data_handler_32._uint32 << endl;
    cout << "_data_handler_64._uint64: " << dec << (uint64)this->_data_handler_64._uint64 << endl;
    cout << "_data_handler_32._float: " << dec << (float)this->_data_handler_32._float << endl;
    cout << "_data_handler_64._double: " << dec << (double)this->_data_handler_64._double << endl;
    cout << "_data_handler_96._long_double: " << dec << (double)this->_data_handler_96._long_double
         << endl;
    // cout << endl;
}
void UdpMessage::log(struct timeval _timeval)
{
#ifndef LOG
    return;
#endif
    //// ofstream out("log.txt", ios_base::app);
    // ofstream out(this->logFilePathName.toStdString(), ios_base::app);
    // current date/time based on current system
    // time_t now = time(nullptr);
    time_t _time_t = _timeval.tv_sec;
    // cout << "Number of seconds since January 1,1970 is:: " << now << endl;
    tm *ltm = localtime(&_time_t);
    if(this->logFilePathName.compare("") == 0)
    {
        this->logFilePathName = "log/log_";
        this->logFilePathName.append(QString::number(1900 + ltm->tm_year));
        if((0 + ltm->tm_mon) < 10) this->logFilePathName.append("0");
        this->logFilePathName.append(QString::number(1 + ltm->tm_mon));
        if((0 + ltm->tm_mday) < 10) this->logFilePathName.append("0");
        this->logFilePathName.append(QString::number(ltm->tm_mday));

            this->logFilePathName.append("_");
        if((0 + ltm->tm_hour) < 10) this->logFilePathName.append("0");
        this->logFilePathName.append(QString::number(0 + ltm->tm_hour));
        if((0 + ltm->tm_min) < 10) this->logFilePathName.append("0");
        this->logFilePathName.append(QString::number(0 + ltm->tm_min));
        if((0 + ltm->tm_sec) < 10) this->logFilePathName.append("0");
        this->logFilePathName.append(QString::number(ltm->tm_sec));
        this->logFilePathName.append(".txt");
    }
    QString qString = "";
    qString.append(QString::number(1900 + ltm->tm_year));
    qString.append("/");
    if((1 + ltm->tm_mon) < 10) qString.append("0");
    qString.append(QString::number(1 + ltm->tm_mon));
    qString.append("/");
    if(ltm->tm_mday < 10) qString.append("0");
    qString.append(QString::number(ltm->tm_mday));
    qString.append(" ");
    if((0 + ltm->tm_hour) < 10) qString.append("0");
    qString.append(QString::number(0 + ltm->tm_hour));
    qString.append(":");
    if((0 + ltm->tm_min) < 10) qString.append("0");
    qString.append(QString::number(0 + ltm->tm_min));
    qString.append(":");
    if((0 + ltm->tm_sec) < 10) qString.append("0");
    qString.append(QString::number(ltm->tm_sec));
    qString.append(".");
    if(_timeval.tv_usec < 10)
    {
        qString.append("00000");
    } else if(_timeval.tv_usec < 100)
    {
        qString.append("0000");
    } else if(_timeval.tv_usec < 1000)
    {
        qString.append("000");
    } else if(_timeval.tv_usec < 10000)
    {
        qString.append("00");
    } else if(_timeval.tv_usec < 100000)
    {
        qString.append("0");
    }
    qString.append(QString::number(_timeval.tv_usec));
    // ofstream out("log.txt", ios_base::app);
    ofstream out(this->logFilePathName.toStdString(), ios_base::app);
    out << endl;
    out << "New Message..." << endl;
    out << "Date Time: " << qString.toStdString() << endl;
    out << "Sequence: " << dec << this->sequence << endl;
    out << "Id: " << dec << this->id << endl;
    out << "Info: " << this->info.toStdString() << endl;

        out << "Value: " << dec << this->value << endl;
    out << "Array: ";
    for(uint32 i = 0; i < this->length; i++)
    {
        if(this->array[i] < 0x0A)
        {
            out << "0x0" << hex << (int)this->array[i] << " ";
        } else
        {
            out << "0x" << hex << (int)this->array[i] << " ";
        }
    }
    out << endl;
    out << "_data_handler_8._uint8: " << dec << (uint32)this->_data_handler_8._uint8 << endl;
    out << "_data_handler_16._uint16: " << dec << (uint32)this->_data_handler_16._uint16 << endl;
    out << "_data_handler_32._uint32: " << dec << (uint32)this->_data_handler_32._uint32 << endl;
    out << "_data_handler_64._uint64: " << dec << (uint64)this->_data_handler_64._uint64 << endl;
    out << "_data_handler_32._float: " << dec << (float)this->_data_handler_32._float << endl;
    out << "_data_handler_64._double: " << dec << (double)this->_data_handler_64._double << endl;
    out << "_data_handler_96._long_double: " << dec << (double)this->_data_handler_96._long_double
        << endl;
    // out << endl;
    out.close();
}
uint32 UdpMessage::getSequence() const
{
    return sequence;
}
void UdpMessage::setSequence(const uint32 &value)
{
    sequence = value;
}
data_handler_8 UdpMessage::getData_handler_8() const
{
    return _data_handler_8;
}
void UdpMessage::setData_handler_8(const data_handler_8 &data_handler_8)
{
    _data_handler_8 = data_handler_8;
}
data_handler_16 UdpMessage::getData_handler_16() const
{
    return _data_handler_16;
}
void UdpMessage::setData_handler_16(const data_handler_16 &data_handler_16)
{
    _data_handler_16 = data_handler_16;
}
    data_handler_32 UdpMessage::getData_handler_32() const
{
    return _data_handler_32;
}
void UdpMessage::setData_handler_32(const data_handler_32 &data_handler_32)
{
    _data_handler_32 = data_handler_32;
}
data_handler_64 UdpMessage::getData_handler_64() const
{
    return _data_handler_64;
}
void UdpMessage::setData_handler_64(const data_handler_64 &data_handler_64)
{
    _data_handler_64 = data_handler_64;
}
data_handler_96 UdpMessage::getData_handler_96() const
{
    return _data_handler_96;
}
void UdpMessage::setData_handler_96(const data_handler_96 &data_handler_96)
{
    _data_handler_96 = data_handler_96;
}
QString UdpMessage::getLogFilePathName() const
{
    return logFilePathName;
}
void UdpMessage::setLogFilePathName(const QString &value)
{
    logFilePathName = value;
}
double UdpMessage::getValue() const
{
    return this->value;
}
void UdpMessage::setValue(double value)
{
    this->value = value;
}
