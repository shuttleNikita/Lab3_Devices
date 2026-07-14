#include <QTest>
#include <QtTest/QtTest>
#include "../device.h"
// add necessary includes here

class DeviceTest : public QObject
{
    Q_OBJECT

public:
    DeviceTest();
    ~DeviceTest() override;

private slots:
    void initTestCase();
    void init();
    void cleanupTestCase();
    void cleanup();
    void test_case1();


    void testDeviceCreation();
    void testDeviceModification();
    void testBinarySerialization();
    void testTextSerialization();
    void testValidationAndErrorHandling();
};

DeviceTest::DeviceTest() {}

DeviceTest::~DeviceTest() = default;

void DeviceTest::initTestCase()
{
    // code to be executed before the first test function
}

void DeviceTest::init()
{
    // code to be executed before each test function
}

void DeviceTest::cleanupTestCase()
{
    // code to be executed after the last test function
}

void DeviceTest::cleanup()
{
    // code to be executed after each test function
}

void DeviceTest::test_case1() {}



void DeviceTest::testDeviceCreation()
{
    Device dev;
    dev.name = "Спектрометр X-100";
    dev.manufacturer = "TechCorp";
    dev.serialNumber = 123456789;
    dev.productionYear = 2021;
    dev.status = "В эксплуатации";

    QCOMPARE(dev.name, QString("Спектрометр X-100"));
    QCOMPARE(dev.manufacturer, QString("TechCorp"));
    QCOMPARE(dev.serialNumber, qlonglong(123456789));
    QCOMPARE(dev.productionYear, 2021);
    QCOMPARE(dev.status, QString("В эксплуатации"));
    QVERIFY(!dev.isEmpty());
}

void DeviceTest::testDeviceModification()
{
    Device dev;
    dev.name = "Осциллограф";
    dev.manufacturer = "RadioTech";
    dev.serialNumber = 111;
    dev.productionYear = 2015;
    dev.status = "На ремонте";

    dev.status = "Списан";
    dev.productionYear = 2014;

    QCOMPARE(dev.status, QString("Списан"));
    QCOMPARE(dev.productionYear, 2014);
}

void DeviceTest::testBinarySerialization()
{
    Device originalDev;
    originalDev.name = "Мультиметр Y-200";
    originalDev.manufacturer = "MeasureInc";
    originalDev.serialNumber = 987654321;
    originalDev.productionYear = 2023;
    originalDev.status = "В эксплуатации";

    QTemporaryFile tempFile;
    QVERIFY(tempFile.open());

    QDataStream out(&tempFile);
    out << originalDev;
    tempFile.close();

    QVERIFY(tempFile.open());
    QDataStream in(&tempFile);
    Device loadedDev;
    in >> loadedDev;

    QCOMPARE(loadedDev.name, originalDev.name);
    QCOMPARE(loadedDev.manufacturer, originalDev.manufacturer);
    QCOMPARE(loadedDev.serialNumber, originalDev.serialNumber);
    QCOMPARE(loadedDev.productionYear, originalDev.productionYear);
    QCOMPARE(loadedDev.status, originalDev.status);
}

void DeviceTest::testTextSerialization()
{
    Device originalDev;
    originalDev.name = "Генератор Z-300";
    originalDev.manufacturer = "WaveCorp";
    originalDev.serialNumber = 555555;
    originalDev.productionYear = 2020;
    originalDev.status = "На ремонте";

    QTemporaryFile tempFile;
    QVERIFY(tempFile.open());

    QTextStream out(&tempFile);
    out << originalDev;
    tempFile.close();


    QVERIFY(tempFile.open());
    QTextStream in(&tempFile);
    Device loadedDev;
    in >> loadedDev;

    QCOMPARE(loadedDev.name, originalDev.name);
    QCOMPARE(loadedDev.manufacturer, originalDev.manufacturer);
    QCOMPARE(loadedDev.serialNumber, originalDev.serialNumber);
    QCOMPARE(loadedDev.productionYear, originalDev.productionYear);
    QCOMPARE(loadedDev.status, originalDev.status);
}

void DeviceTest::testValidationAndErrorHandling()
{
    Device emptyDev;
    QVERIFY(emptyDev.isEmpty());


    Device partialDev;
    partialDev.name = "Только имя";
    QVERIFY(!partialDev.isEmpty());

    QTemporaryFile tempFile;
    QVERIFY(tempFile.open());
    QTextStream out(&tempFile);
    out << "ПоврежденнаяСтрока;БезСерийника\n";
    tempFile.close();

    QVERIFY(tempFile.open());
    QTextStream in(&tempFile);
    Device corruptedDev;
    in >> corruptedDev;

    QCOMPARE(corruptedDev.name, QString());
    QCOMPARE(corruptedDev.serialNumber, qlonglong(0));
}

QTEST_APPLESS_MAIN(DeviceTest)

#include "tst_devicetest.moc"
