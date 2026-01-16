#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <QString>
#include <QDate>

class Validator {
public:
    static bool validateName(const QString& name);
    static bool validatePhone(const QString& phone);
    static bool validateEmail(const QString& email);
    static bool validateDate(const QString& date);
    static QString trim(const QString& str);
    static bool validateDate(const QDate& date);
};

#endif
