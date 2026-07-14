#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    isModified = false;
    model = new QStandardItemModel(0, 5, this);
    model->setHorizontalHeaderLabels({"Название", "Производитель", "Серийный номер", "Год выпуска", "Статус"});
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView->setModel(model);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::newFile()
{
    if (maybeSave()) {
        devices.clear();
        clearInputFields();
        updateTable();
        isModified = false;
    }
}

void MainWindow::openTextFile()
{
    if (!maybeSave())
        return;

    QString filename = QFileDialog::getOpenFileName(this, "Открыть текстовый файл", "", "Text Files (*.txt);;All Files (*)");
    if (filename.isEmpty())
        return;

    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл: " + file.errorString());
        return;
    }

    devices.clear();
    QTextStream in(&file);
    while (!in.atEnd()) {
        Device dev;
        in >> dev;
        if (!dev.isEmpty()) {
            devices.append(dev);
        }
    }
    file.close();

    isModified = false;
    updateTable();
}

void MainWindow::openBinaryFile()
{
    if (!maybeSave())
        return;

    QString fileName = QFileDialog::getOpenFileName(this, "Открыть бинарный файл", "", "Binary Files (*.dat);;All Files (*)");

    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл: " + file.errorString());
        return;
    }

    devices.clear();
    QDataStream in(&file);
    in.setVersion(QDataStream::Qt_6_0);

    while (!in.atEnd()) {
        Device dev;
        in >> dev;
        if (!dev.isEmpty()) {
            devices.append(dev);
        }
    }
    file.close();

    isModified = false;
    updateTable();
}

void MainWindow::saveTextFile()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить текстовый файл", "", "Text Files (*.txt);;All Files (*)");
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить файл: " + file.errorString());
        return;
    }

    QTextStream out(&file);
    for (const Device &dev : devices) {
        out << dev;
    }
    file.close();

    isModified = false;
}

void MainWindow::saveBinaryFile()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить бинарный файл", "", "Binary Files (*.dat);;All Files (*)");
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить файл: " + file.errorString());
        return;
    }

    QDataStream out(&file);
    out.setVersion(QDataStream::Qt_6_0);
    for (const Device &dev : devices) {
        out << dev;
    }
    file.close();

    isModified = false;
}

void MainWindow::addDevice()
{
    if (!validateInput())
        return;

    Device dev;
    dev.name = ui->nameEdit->text().trimmed();
    dev.manufacturer = ui->manufacturerEdit->text().trimmed();
    dev.serialNumber = ui->serialNumberSpin->value();
    dev.productionYear = ui->yearSpin->value();
    dev.status = ui->statusCombo->currentText();

    devices.append(dev);
    isModified = true;
    updateTable();
    clearInputFields();
}

void MainWindow::editDevice()
{
    int row = ui->tableView->currentIndex().row();
    if (row < 0) {
        QMessageBox::information(this, "Информация", "Выберите запись для редактирования.");
        return;
    }
    if (!validateInput())
        return;

    Device &dev = devices[row];
    dev.name = ui->nameEdit->text().trimmed();
    dev.manufacturer = ui->manufacturerEdit->text().trimmed();
    dev.serialNumber = ui->serialNumberSpin->value();
    dev.productionYear = ui->yearSpin->value();
    dev.status = ui->statusCombo->currentText();

    isModified = true;
    updateTable();
}

void MainWindow::deleteDevice()
{
    int row = ui->tableView->currentIndex().row();
    if (row < 0) {
        QMessageBox::information(this, "Информация", "Выберите запись для удаления.");
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Подтверждение удаления",
                                  "Вы уверены, что хотите удалить устройство " + devices[row].name + "?",
                                  QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        QString name = devices[row].name;
        devices.removeAt(row);
        isModified = true;
        updateTable();
        clearInputFields();
    }
}

void MainWindow::searchDevice()
{
    bool found = false;
    QString searchText = ui->searchEdit->text().trimmed().toLower();
    if (searchText.isEmpty()) {
        updateTable();
        return;
    }

    for (int i = 0; i < devices.size(); ++i) {
        if (devices[i].name.toLower().contains(searchText) ||
            devices[i].manufacturer.toLower().contains(searchText)) {

            ui->tableView->selectRow(i);
            ui->tableView->scrollTo(model->index(i, 0));
            onDeviceSelected(model->index(i, 0));
            found = true;
        }
    }
    if (found){
        return;
    }
    else{
        QMessageBox::information(this, "Поиск", "Устройство не найдено.");
    }

}

void MainWindow::sortByName()
{
    std::sort(devices.begin(), devices.end(), [](const Device &a, const Device &b) {
        return a.name.toLower() < b.name.toLower();
    });
    isModified = true;
    updateTable();
}

void MainWindow::sortByYear()
{
    std::sort(devices.begin(), devices.end(), [](const Device &a, const Device &b) {
        return a.productionYear < b.productionYear;
    });
    isModified = true;
    updateTable();
}

void MainWindow::updateTable()
{
    model->removeRows(0, model->rowCount());

    for (int i = 0; i < devices.size(); ++i) {
        const Device &dev = devices[i];
        QList<QStandardItem*> row;
        row.append(new QStandardItem(dev.name));
        row.append(new QStandardItem(dev.manufacturer));
        row.append(new QStandardItem(QString::number(dev.serialNumber)));
        row.append(new QStandardItem(QString::number(dev.productionYear)));
        row.append(new QStandardItem(dev.status));
        model->appendRow(row);
        for (QStandardItem* item : row){
            item->setFlags(item->flags() & ~Qt::ItemIsEditable);
        }

    }
    // ui->tableView->resizeColumnsToContents();
}

void MainWindow::clearInputFields()
{
    ui->nameEdit->clear();
    ui->manufacturerEdit->clear();
    ui->serialNumberSpin->setValue(0);
    ui->yearSpin->setValue(QDate::currentDate().year());
    ui->statusCombo->setCurrentIndex(0);
    ui->tableView->clearSelection();
}

bool MainWindow::validateInput()
{
    if (ui->nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка ввода", "Поле 'Название' не может быть пустым!");
        return false;
    }
    if (ui->manufacturerEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка ввода", "Поле 'Производитель' не может быть пустым!");
        return false;
    }
    if (ui->serialNumberSpin->value() == 0) {
        QMessageBox::warning(this, "Ошибка ввода", "Серийный номер должен быть больше 0!");
        return false;
    }
    return true;
}

bool MainWindow::maybeSave()
{
    if (!isModified)
        return true;

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Несохраненные изменения",
                                  "Данные были изменены. Сохранить перед продолжением?",
                                  QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);

    if (reply == QMessageBox::Save) {
        saveTextFile();
        return !isModified;
    }
    else if (reply == QMessageBox::Cancel) {
        return false;
    }
    return true;
}

void MainWindow::onDeviceSelected(const QModelIndex &index)
{
    int row = index.row();
    if (row < 0 || row >= devices.size())
        return;

    const Device &dev = devices[row];

    ui->nameEdit->setText(dev.name);
    ui->manufacturerEdit->setText(dev.manufacturer);
    ui->serialNumberSpin->setValue(dev.serialNumber);
    ui->yearSpin->setValue(dev.productionYear);

    int statusIdx = ui->statusCombo->findText(dev.status);
    if (statusIdx >= 0)
        ui->statusCombo->setCurrentIndex(statusIdx);
}


void MainWindow::on_tableView_clicked(const QModelIndex &index)
{
    onDeviceSelected(index);
}


void MainWindow::on_newAction_triggered()
{
    newFile();
}


void MainWindow::on_openTextAction_triggered()
{
    openTextFile();
}


void MainWindow::on_openBinAction_triggered()
{
    openBinaryFile();
}


void MainWindow::on_saveTextAction_triggered()
{
    saveTextFile();
}


void MainWindow::on_exitAction_triggered()
{
    close();
}


void MainWindow::on_saveBinAction_triggered()
{
    saveBinaryFile();
}


void MainWindow::on_aboutAction_triggered()
{
    QMessageBox::about(this, "О программе", "Лабораторная работа 3, вариант 11.");
}


void MainWindow::on_addAction_triggered()
{
    addDevice();
}


void MainWindow::on_editAction_triggered()
{
    editDevice();
}


void MainWindow::on_searchAction_triggered()
{
    searchDevice();
}


void MainWindow::on_sortYearAction_triggered()
{
    sortByYear();
}


void MainWindow::on_sortNameAction_triggered()
{
    sortByName();
}


void MainWindow::on_btnAdd_clicked()
{
    addDevice();
}


void MainWindow::on_btnDelete_clicked()
{
    deleteDevice();
}


void MainWindow::on_btnEdit_clicked()
{
    editDevice();
}


void MainWindow::on_btnSearch_clicked()
{
    searchDevice();
}


void MainWindow::on_deleteAction_triggered()
{
    deleteDevice();
}

