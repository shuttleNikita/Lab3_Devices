#ifndef DEVICE_H
#define DEVICE_H

#include <QString>
#include <QDataStream>
#include <QTextStream>
#include <QList>

struct Device {
    QString name;
    QString manufacturer;
    long long serialNumber = 0;
    int productionYear = 0;
    QString status;

    bool isEmpty() const;

    friend QDataStream& operator<<(QDataStream &out, const Device &dev);
    friend QDataStream& operator>>(QDataStream &in, Device &dev);
    friend QTextStream& operator<<(QTextStream &out, const Device &dev);
    friend QTextStream& operator>>(QTextStream &in, Device &dev);
};



#endif // DEVICE_H
