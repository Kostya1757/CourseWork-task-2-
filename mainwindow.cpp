#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "contactdialog.h"
#include <QMessageBox>
#include <QDebug>
#include <QAbstractItemView>
#include <QHeaderView>
#include <QStandardItem>
#include <QStandardItemModel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , phoneBook(new PhoneBook(this))
    , model(new QStandardItemModel(this))
{
    ui->setupUi(this);

    // Кнопки
    connect(ui->addButton, &QPushButton::clicked, this, &MainWindow::on_addButton_clicked);
    connect(ui->editButton, &QPushButton::clicked, this, &MainWindow::on_editButton_clicked);
    connect(ui->deleteButton, &QPushButton::clicked, this, &MainWindow::on_deleteButton_clicked);
    connect(ui->searchButton, &QPushButton::clicked, this, &MainWindow::on_searchButton_clicked);
    connect(ui->sortButton, &QPushButton::clicked, this, &MainWindow::on_sortButton_clicked);
    connect(ui->exitButton, &QPushButton::clicked, this, &MainWindow::on_exitButton_clicked);

    // Поле поиска
    connect(ui->searchLineEdit, &QLineEdit::textChanged, this, &MainWindow::on_searchLineEdit_textChanged);

    // Таблица
    connect(ui->tableView, &QTableView::doubleClicked, this, &MainWindow::on_tableView_doubleClicked);

    // Меню
    connect(ui->actionExport, &QAction::triggered, this, &MainWindow::on_actionExport_triggered);
    connect(ui->actionExit, &QAction::triggered, this, &MainWindow::on_actionExit_triggered);
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::on_actionAbout_triggered);
    // =============================================

    // Настройка таблицы
    setupTable();

    // Подключение сигналов PhoneBook
    connect(phoneBook, &PhoneBook::contactsChanged, this, &MainWindow::refreshContactsTable);
    connect(phoneBook, &PhoneBook::errorOccurred, this, &MainWindow::showError);

    // Обновление таблицы при запуске
    refreshContactsTable();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::setupTable() {
    model->setHorizontalHeaderLabels({
        "№", "Фамилия", "Имя", "Отчество", "Email",
        "Телефон", "Дата рождения", "Адрес"
    });

    ui->tableView->setModel(model);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
}

void MainWindow::refreshContactsTable() {
    model->removeRows(0, model->rowCount());

    const auto& contacts = phoneBook->getAllContacts();
    for (int i = 0; i < contacts.size(); ++i) {
        const Contact& contact = contacts[i];

        QList<QStandardItem*> rowItems;
        rowItems << new QStandardItem(QString::number(i + 1));
        rowItems << new QStandardItem(contact.getLastName());
        rowItems << new QStandardItem(contact.getFirstName());
        rowItems << new QStandardItem(contact.getMiddleName());
        rowItems << new QStandardItem(contact.getEmail());
        rowItems << new QStandardItem(contact.getPhoneNumbersString());
        rowItems << new QStandardItem(contact.getBirthDateString());
        rowItems << new QStandardItem(contact.getAddress());

        model->appendRow(rowItems);
    }

    ui->tableView->resizeColumnsToContents();
}

void MainWindow::on_addButton_clicked() {
    showContactDialog(false);
}

void MainWindow::on_editButton_clicked() {
    QModelIndexList selected = ui->tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Предупреждение", "Выберите контакт для редактирования");
        return;
    }

    int index = selected.first().row();
    showContactDialog(true, index);
}

void MainWindow::on_deleteButton_clicked() {
    QModelIndexList selected = ui->tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Предупреждение", "Выберите контакт для удаления");
        return;
    }

    int index = selected.first().row();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Подтверждение",
                                  "Вы уверены, что хотите удалить этот контакт?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        phoneBook->removeContact(index);
    }
}

void MainWindow::on_searchButton_clicked() {
    QString searchText = ui->searchLineEdit->text().trimmed();
    if (searchText.isEmpty()) {
        refreshContactsTable();
        return;
    }

    auto results = phoneBook->searchByName(searchText);

    model->removeRows(0, model->rowCount());
    for (int i = 0; i < results.size(); ++i) {
        const Contact& contact = results[i];

        QList<QStandardItem*> rowItems;
        rowItems << new QStandardItem(QString::number(i + 1));
        rowItems << new QStandardItem(contact.getLastName());
        rowItems << new QStandardItem(contact.getFirstName());
        rowItems << new QStandardItem(contact.getMiddleName());
        rowItems << new QStandardItem(contact.getEmail());
        rowItems << new QStandardItem(contact.getPhoneNumbersString());
        rowItems << new QStandardItem(contact.getBirthDateString());
        rowItems << new QStandardItem(contact.getAddress());

        model->appendRow(rowItems);
    }
}

void MainWindow::on_searchLineEdit_textChanged(const QString &text) {
    if (text.isEmpty()) {
        refreshContactsTable();
    }
}

void MainWindow::on_sortButton_clicked() {
    phoneBook->sortByLastName();
    QMessageBox::information(this, "Сортировка", "Контакты отсортированы по фамилии");
}

void MainWindow::on_exitButton_clicked() {
    close();
}

void MainWindow::on_actionExit_triggered() {
    close();
}

void MainWindow::on_actionExport_triggered() {
    QMessageBox::information(this, "Экспорт", "Экспорт в разработке...");
}

void MainWindow::on_actionAbout_triggered() {
    QMessageBox::about(this, "О программе",
        "Телефонная книга v1.0\n\n"
        "Программа для управления контактами.\n"
        "Поддерживает добавление, редактирование,\n"
        "поиск и сортировку контактов.");
}

void MainWindow::on_tableView_doubleClicked(const QModelIndex &index) {
    if (index.isValid()) {
        showContactDialog(true, index.row());
    }
}

void MainWindow::showContactDialog(bool isEditMode, int index) {
    ContactDialog dialog(this);

    if (isEditMode && index >= 0) {
        try {
            Contact contact = phoneBook->getContact(index);
            dialog.setContact(contact);
            dialog.setWindowTitle("Редактирование контакта");
        }
        catch (const std::exception& e) {
            showError(e.what());
            return;
        }
    } else {
        dialog.setWindowTitle("Добавление контакта");
    }

    if (dialog.exec() == QDialog::Accepted) {
        try {
            Contact contact = dialog.getContact();

            if (isEditMode && index >= 0) {
                phoneBook->editContact(index, contact);
            } else {
                phoneBook->addContact(contact);
            }
        }
        catch (const std::exception& e) {
            showError(e.what());
        }
    }
}

void MainWindow::showError(const QString& message) {
    QMessageBox::critical(this, "Ошибка", message);
}
