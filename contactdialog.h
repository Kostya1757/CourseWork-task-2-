#ifndef CONTACTDIALOG_H
#define CONTACTDIALOG_H

#include <QDialog>
#include "contact.h"

class QLineEdit;
class QDateEdit;
class QTextEdit;
class QVBoxLayout;
class QHBoxLayout;
class QPushButton;
class QLabel;

class ContactDialog : public QDialog {
    Q_OBJECT

public:
    explicit ContactDialog(QWidget *parent = nullptr);
    ~ContactDialog();

    Contact getContact() const;
    void setContact(const Contact& contact);

private slots:
    void accept() override;

private:
    // Указатели на виджеты
    QLineEdit *firstNameEdit;
    QLineEdit *lastNameEdit;
    QLineEdit *middleNameEdit;
    QLineEdit *emailEdit;
    QLineEdit *phoneEdit;
    QDateEdit *birthDateEdit;
    QTextEdit *addressEdit;

    void setupUi();
    bool validateInput();
};

#endif
