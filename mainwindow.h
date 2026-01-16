#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStandardItemModel>
#include "phonebook.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addButton_clicked();
    void on_editButton_clicked();
    void on_deleteButton_clicked();
    void on_searchButton_clicked();
    void on_sortButton_clicked();
    void on_exitButton_clicked();
    void on_actionExport_triggered();
    void on_actionExit_triggered();
    void on_actionAbout_triggered();
    void on_tableView_doubleClicked(const QModelIndex &index);
    void on_searchLineEdit_textChanged(const QString &text);

private:
    Ui::MainWindow *ui;
    PhoneBook *phoneBook;
    QStandardItemModel *model;

    void setupTable();
    void refreshContactsTable();
    void showError(const QString& message);
    void showContactDialog(bool isEditMode, int index = -1);
};

#endif
