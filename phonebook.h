#ifndef PHONEBOOK_H
#define PHONEBOOK_H

#include "contact.h"
#include <QObject>
#include <QVector>
#include <QString>

class PhoneBook : public QObject {
    Q_OBJECT

private:
    QVector<Contact> contacts;
    QString filename;

    void saveToFile();
    void loadFromFile();
    QString toLower(const QString& str) const;

public:
    explicit PhoneBook(QObject* parent = nullptr, const QString& file = "phonebook.txt");

    // Основные операции
    void addContact(const Contact& contact);
    void removeContact(int index);
    void editContact(int index, const Contact& newContact);
    QVector<Contact> searchByName(const QString& name) const;
    void sortByLastName();

    // Геттеры
    const QVector<Contact>& getAllContacts() const { return contacts; }
    int getContactCount() const { return contacts.size(); }
    Contact getContact(int index) const;

    // Проверка индекса
    bool isValidIndex(int index) const { return index >= 0 && index < contacts.size(); }

signals:
    void contactsChanged();
    void errorOccurred(const QString& message);
};

#endif
