#include <includes.h>
using namespace std;

int main(int argc, char *argv[])
{
    int r = -1;
    QString ip = "", port = "", IPAddress = "";
    QVariant IPAddressVariant = "";
    QGuiApplication app(argc, argv);

#ifdef DEBUG
    // usado para testes
    UdpSocketSend udpSocketSend;
    cout << "uint8: " << sizeof (uint8) << endl;
    cout << "uint16: " << sizeof (uint16) << endl;
    cout << "uint32: " << sizeof (uint32) << endl;
    cout << "uint64: " << sizeof (uint64) << endl;
    cout << "float: " << sizeof (float) << endl;
    cout << "double: " << sizeof (double) << endl;
    cout << "long double: " << sizeof (long double) << endl;
    cout << "argc: " << dec << argc << endl;
#endif

    // processa os parâmetros recebidos da linha de comando
    for(int i = 0; i < argc; i++){
#ifdef DEBUG
        cout << "argv[" << dec << i << "]: " << argv[i] << endl;
#endif
        if(strcmp("--ip", argv[i]) == 0){
            ip = argv[i + 1];
        }
        else if(strcmp("--port", argv[i]) == 0){
            port = argv[i + 1];
        }
    }
    // declara e inicializa objetos das classes criadas nesse projeto
    QQmlApplicationEngine myEngine;
    qmlRegisterType<UdpSocketSend>("udpSocketSend", 1, 0, "UdpSocketSend");
    Simterface simterface;
    UdpMessage udpMessage;
    UdpSocket udpSocket;
    udpSocket.setSimterface(&simterface);
    udpSocket.setUdpMessage(&udpMessage);
    myEngine.loadFromModule("Simterface", "Main"); //Estava abrindo duas janelas, não é necessário
    if (myEngine.rootObjects().isEmpty()){
        return -1;
    }
    QObject *rootObject = myEngine.rootObjects().first();
    simterface.setObject(rootObject);
    IPAddressVariant = rootObject->property("ip");
    IPAddress = IPAddressVariant.toString();
    for(int i = 0; i < argc; i++){
        #ifdef DEBUG
        cout << "argv[" << dec << i << "]: " << argv[i] << endl;
        #endif
        if(strcmp("--ip", argv[i]) == 0){
            ip = argv[i + 1];
        }
        else if(strcmp("--port", argv[i]) == 0){
            port = argv[i + 1];
        }
    }
    if(ip != "") udpSocket.setIp(IPAddress);
    if(port != "") udpSocket.setPort((uint16)port.toUInt());
    udpSocket.init(IPAddress);
    Properties properties;
    myEngine.rootContext()->setContextProperty("properties", &properties);
    QObject::connect(&properties, &Properties::ipChanged, [&]() {
        IPAddressVariant = rootObject->property("ip");
        IPAddress = IPAddressVariant.toString();
        udpSocket.release();
        udpSocket.setIp(IPAddress);
        udpSocket.init(IPAddress);
    });
    QObject::connect(&myEngine, &QQmlApplicationEngine::objectCreationFailed, &app, []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);
    return app.exec();

}
