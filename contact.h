#ifndef CONTACT_H
#define CONTACT_H

#include <QString>
#include <QStringList>
#include <QDate>
#include <QTextStream>
#include <stdexcept>

class Contact {
private:
    QString firstName;
    QString lastName;
    QString middleName;
    QString address;
    QDate birthDate;
    QString email;
    QStringList phoneNumbers;

public:
    Contact() = default;
    Contact(const QString& fn, const QString& ln, const QString& em, const QString& phone);

    // Сеттеры
    void setFirstName(const QString& fn);
    void setLastName(const QString& ln);
    void setMiddleName(const QString& mn);
    void setEmail(const QString& em);
    void setBirthDate(const QDate& bd);
    void setBirthDateFromString(const QString& bd);
    void setAddress(const QString& addr);
    void addPhoneNumber(const QString& phone);
    void removePhoneNumber(int index);
    void clearPhoneNumbers();

    // Геттеры
    QString getFirstName() const { return firstName; }
    QString getLastName() const { return lastName; }
    QString getMiddleName() const { return middleName; }
    QString getAddress() const { return address; }
    QDate getBirthDate() const { return birthDate; }
    QString getBirthDateString() const;
    QString getEmail() const { return email; }
    QStringList getPhoneNumbers() const { return phoneNumbers; }
    QString getPhoneNumbersString() const;

    // Методы для работы с данными
    QString toString() const;
    QString toFileString() const;
    static Contact fromFileString(const QString& line);

    // Операторы для сортировки
    bool operator<(const Contact& other) const;
};

#endif
