#include "phonebook.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QDebug>
#include <algorithm>

PhoneBook::PhoneBook(QObject* parent, const QString& file)
    : QObject(parent), filename(file) {
    loadFromFile();
}

void PhoneBook::addContact(const Contact& contact) {
    contacts.append(contact);
    saveToFile();
    emit contactsChanged();
}

void PhoneBook::removeContact(int index) {
    if (isValidIndex(index)) {
        contacts.removeAt(index);
        saveToFile();
        emit contactsChanged();
    } else {
        emit errorOccurred("Неверный индекс контакта");
    }
}

void PhoneBook::editContact(int index, const Contact& newContact) {
    if (isValidIndex(index)) {
        contacts[index] = newContact;
        saveToFile();
        emit contactsChanged();
    } else {
        emit errorOccurred("Неверный индекс контакта");
    }
}

Contact PhoneBook::getContact(int index) const {
    if (isValidIndex(index)) {
        return contacts[index];
    }
    throw std::out_of_range("Неверный индекс контакта");
}

QVector<Contact> PhoneBook::searchByName(const QString& name) const {
    QVector<Contact> results;
    QString lowerName = toLower(name);

    for (const auto& contact : contacts) {
        QString fullName = contact.getLastName() + " " +
                          contact.getFirstName() + " " +
                          contact.getMiddleName();
        if (toLower(fullName).contains(lowerName)) {
            results.append(contact);
        }
    }
    return results;
}

void PhoneBook::sortByLastName() {
    std::sort(contacts.begin(), contacts.end());
    saveToFile();
    emit contactsChanged();
}

void PhoneBook::saveToFile() {
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        emit errorOccurred("Не удалось открыть файл для записи: " + filename);
        return;
    }

    QTextStream out(&file);
    out.setCodec("UTF-8");

    for (const auto& contact : contacts) {
        out << contact.toFileString() << "\n";
    }

    file.close();
}

void PhoneBook::loadFromFile() {
    QFile file(filename);
    if (!file.exists()) {
        // Файла может не быть при первом запуске
        return;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        emit errorOccurred("Не удалось открыть файл для чтения: " + filename);
        return;
    }

    contacts.clear();
    QTextStream in(&file);
    in.setCodec("UTF-8");

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty()) {
            try {
                contacts.append(Contact::fromFileString(line));
            }
            catch (const std::exception& e) {
                qWarning() << "Ошибка загрузки контакта:" << e.what();
            }
        }
    }

    file.close();
}

QString PhoneBook::toLower(const QString& str) const {
    return str.toLower();
}
