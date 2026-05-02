#pragma once
// este arquivo inclui todas a bibliotecas e dependências utilizadas no projeto
// todos os demais arquivos deste projeto devem incluir este arquivo "includes.h"
#ifndef INCLUDES_H
#define INCLUDES_H
    // definicões usadas para controlar se alguns trechos do programa serão ou não incluidos durante compilação
#define DEBUG
#define LOG
#define CSV
//#define REVERSE
// C++
#include <iostream>
//#include <cstdlib>
//#include <string>
//#include <thread>
#include <fstream>
#include <ctime>
#include <chrono>
// C ANSI
//#include <stdio.h>
//#include <stdlib.h>
//#include <pthread.h>
#include <unistd.h>
//#include <string.h>
//#include <time.h>
#include <sys/time.h>
// Qt
//#include <QCoreApplication>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlEngine>
#include <QQmlComponent>
#include <QQmlProperty>
#include <QQmlContext>
#include <QObject>
#include <QUdpSocket>
//#include <QFile>
#include <QtMath>
// local
#include "utils.h"
#include "simterface.h"
#include "udpMessage.h"
#include "udpSocket.h"
#include "udpSocketSend.h"
#include "Properties.h"
#endif // INCLUDES_H


