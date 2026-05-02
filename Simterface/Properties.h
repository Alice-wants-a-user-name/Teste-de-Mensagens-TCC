#pragma once
#ifndef PROPERTIES_H
#define PROPERTIES_H
#endif // PROPERTIES_H
#include "includes.h"

class Properties : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString ip READ ip WRITE setip NOTIFY ipChanged)

    public:
        explicit Properties(QObject *parent = nullptr) : QObject(parent), my_ip("192.168.0.13") {

        }

        QString ip() const {
            return my_ip;
        }

        void setip(const QString &newip) {
            if (my_ip != newip) {
                my_ip = newip;
                emit ipChanged();
            }
        }

    signals:
        void ipChanged();

    private:
        QString my_ip;
};
