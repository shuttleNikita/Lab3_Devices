#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include <QStandardItemModel>
#include "device.h"
#include <QFile>
#include <QFileDialog>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}

QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;

    bool isModified;
    QList<Device> devices;
    QStandardItemModel* model;


private slots:
    void newFile();
    void openTextFile();
    void openBinaryFile();
    void saveTextFile();
    void saveBinaryFile();

    void addDevice();
    void editDevice();
    void deleteDevice();

    void searchDevice();
    void sortByName();
    void sortByYear();


    void updateTable();
    void clearInputFields();
    bool validateInput();
    bool maybeSave();

    void onDeviceSelected(const QModelIndex &index);

    void on_newAction_triggered();
    void on_searchAction_triggered();
    void on_sortYearAction_triggered();
    void on_sortNameAction_triggered();
    void on_openTextAction_triggered();
    void on_openBinAction_triggered();
    void on_saveTextAction_triggered();
    void on_exitAction_triggered();
    void on_saveBinAction_triggered();
    void on_aboutAction_triggered();
    void on_addAction_triggered();
    void on_editAction_triggered();
    void on_btnAdd_clicked();
    void on_btnDelete_clicked();
    void on_btnEdit_clicked();
    void on_btnSearch_clicked();
    void on_tableView_clicked(const QModelIndex &index);
    void on_deleteAction_triggered();
};




#endif // MAINWINDOW_H
