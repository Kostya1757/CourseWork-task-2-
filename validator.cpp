#include "validator.h"
#include <QRegularExpression>
#include <QRegularExpressionMatch>
#include <QDebug>

bool Validator::validateName(const QString& name) {
    QString trimmed = trim(name);

    if (trimmed.isEmpty()) {
        qDebug() << "DEBUG: Имя пустое после тримминга";
        return false;
    }

    // Проверяем, что есть хотя бы одна буква
    bool hasLetter = false;
    for (QChar c : trimmed) {
        if (c.isLetter()) {
            hasLetter = true;
            break;
        }
    }

    if (!hasLetter) {
        qDebug() << "DEBUG: Нет букв в имени:" << trimmed;
    }

    return hasLetter;
}

bool Validator::validatePhone(const QString& phone) {
    QString trimmed = trim(phone);

    // Варианты телефонов: +78121234567, 88121234567, +7(812)1234567, 8(812)1234567
    QRegularExpression pattern("^(\\+7|8)[0-9]{10}$|"
                               "^(\\+7|8)\\([0-9]{3}\\)[0-9]{7}$|"
                               "^(\\+7|8)\\([0-9]{3}\\)[0-9]{3}-[0-9]{2}-[0-9]{2}$");

    QRegularExpressionMatch match = pattern.match(trimmed);
    return match.hasMatch();
}

bool Validator::validateEmail(const QString& email) {
    QString trimmed = trim(email);

    // Email: латинские буквы, цифры, @, домен
    QRegularExpression pattern("^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,}$");

    QRegularExpressionMatch match = pattern.match(trimmed);
    return match.hasMatch();
}

bool Validator::validateDate(const QString& date) {
    // Дата в формате ДД.ММ.ГГГГ
    QRegularExpression pattern("^(0[1-9]|[12][0-9]|3[01])\\.(0[1-9]|1[0-2])\\.(\\d{4})$");

    QRegularExpressionMatch match = pattern.match(date);
    if (!match.hasMatch()) return false;

    // Проверка корректности даты
    int day = date.mid(0, 2).toInt();
    int month = date.mid(3, 2).toInt();
    int year = date.mid(6, 4).toInt();

    if (month < 1 || month > 12) return false;
    if (day < 1 || day > 31) return false;

    // Проверка високосного года
    bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    int daysInMonth[] = { 31, isLeap ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (day > daysInMonth[month - 1]) return false;

    // Дата должна быть меньше текущей
    QDate currentDate = QDate::currentDate();
    QDate inputDate(year, month, day);

    return inputDate <= currentDate;
}

bool Validator::validateDate(const QDate& date) {
    return date.isValid() && date <= QDate::currentDate();
}

QString Validator::trim(const QString& str) {
    return str.trimmed();
}
