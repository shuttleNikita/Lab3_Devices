#include "device.h"


bool Device::isEmpty() const
{
    return name.isEmpty() && manufacturer.isEmpty() && serialNumber == 0 && productionYear == 0 && status.isEmpty();
}

QDataStream& operator<<(QDataStream &out, const Device &dev) {
    out << dev.name << dev.manufacturer << dev.serialNumber << dev.productionYear << dev.status;
    return out;
}

QDataStream& operator>>(QDataStream &in, Device &dev) {
    in >> dev.name >> dev.manufacturer >> dev.serialNumber >> dev.productionYear >> dev.status;
    return in;
}


QTextStream& operator<<(QTextStream &out, const Device &dev) {
    out << dev.name << ";" << dev.manufacturer << ";" << dev.serialNumber << ";" << dev.productionYear << ";" << dev.status << "\n";
    return out;
}

QTextStream& operator>>(QTextStream &in, Device &dev) {
    QString line = in.readLine();
    if (line.isEmpty())
        return in;

    QStringList parts = line.split(";");
    if (parts.size() == 5) {
        dev.name = parts[0];
        dev.manufacturer = parts[1];
        dev.serialNumber = parts[2].toLongLong();
        dev.productionYear = parts[3].toInt();
        dev.status = parts[4];
    }
    return in;
}
