#include "contactdialog.h"
#include <QLineEdit>
#include <QDateEdit>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QFormLayout>
#include <QDialogButtonBox>

ContactDialog::ContactDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUi();
    setWindowTitle("Добавить контакт");
}

ContactDialog::~ContactDialog() {
}

void ContactDialog::setupUi() {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QFormLayout *formLayout = new QFormLayout();

    firstNameEdit = new QLineEdit(this);
    lastNameEdit = new QLineEdit(this);
    middleNameEdit = new QLineEdit(this);
    emailEdit = new QLineEdit(this);
    phoneEdit = new QLineEdit(this);
    birthDateEdit = new QDateEdit(this);
    birthDateEdit->setCalendarPopup(true);
    birthDateEdit->setDate(QDate::currentDate());
    addressEdit = new QTextEdit(this);
    addressEdit->setMaximumHeight(100);

    formLayout->addRow("Фамилия:", lastNameEdit);
    formLayout->addRow("Имя:", firstNameEdit);
    formLayout->addRow("Отчество:", middleNameEdit);
    formLayout->addRow("Email:", emailEdit);
    formLayout->addRow("Телефон:", phoneEdit);
    formLayout->addRow("Дата рождения:", birthDateEdit);
    formLayout->addRow("Адрес:", addressEdit);

    mainLayout->addLayout(formLayout);

    QDialogButtonBox *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
        this
    );

    connect(buttonBox, &QDialogButtonBox::accepted, this, &ContactDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &ContactDialog::reject);

    mainLayout->addWidget(buttonBox);
}

Contact ContactDialog::getContact() const {
    Contact contact;
    contact.setFirstName(firstNameEdit->text().trimmed());
    contact.setLastName(lastNameEdit->text().trimmed());
    contact.setMiddleName(middleNameEdit->text().trimmed());
    contact.setEmail(emailEdit->text().trimmed());

    contact.addPhoneNumber(phoneEdit->text().trimmed());

    contact.setBirthDate(birthDateEdit->date());
    contact.setAddress(addressEdit->toPlainText().trimmed());
    return contact;
}

void ContactDialog::setContact(const Contact& contact) {
    firstNameEdit->setText(contact.getFirstName());
    lastNameEdit->setText(contact.getLastName());
    middleNameEdit->setText(contact.getMiddleName());
    emailEdit->setText(contact.getEmail());

    phoneEdit->setText(contact.getPhoneNumbers().join(", "));

    birthDateEdit->setDate(contact.getBirthDate());
    addressEdit->setText(contact.getAddress());
}

void ContactDialog::accept() {
    if (validateInput()) {
        QDialog::accept();
    }
}

bool ContactDialog::validateInput() {  // УБРАТЬ const!
    if (lastNameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Фамилия не может быть пустой");
        return false;
    }
    if (firstNameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Имя не может быть пустым");
        return false;
    }
    return true;
}
