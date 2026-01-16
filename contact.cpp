#include "contact.h"
#include "validator.h"
#include <QDate>
#include <sstream>

// Конструктор с обязательными полями
Contact::Contact(const QString& fn, const QString& ln, const QString& em, const QString& phone)
    : firstName(Validator::trim(fn)), lastName(Validator::trim(ln)), email(Validator::trim(em)) {

    if (!Validator::validateName(firstName) || !Validator::validateName(lastName)) {
        throw std::invalid_argument("Неверное имя или фамилия.");
    }
    if (!Validator::validateEmail(email)) {
        throw std::invalid_argument("Неверный адрес электронной почты");
    }
    addPhoneNumber(phone);
}

// Сеттеры
void Contact::setFirstName(const QString& fn) {
    QString trimmed = Validator::trim(fn);
    if (!Validator::validateName(trimmed))
        throw std::invalid_argument("Неверное имя");
    firstName = trimmed;
}

void Contact::setLastName(const QString& ln) {
    QString trimmed = Validator::trim(ln);
    if (!Validator::validateName(trimmed))
        throw std::invalid_argument("Неверная фамилия");
    lastName = trimmed;
}

void Contact::setMiddleName(const QString& mn) {
    QString trimmed = Validator::trim(mn);
    if (!trimmed.isEmpty() && !Validator::validateName(trimmed))
        throw std::invalid_argument("Неверное отчество");
    middleName = trimmed;
}

void Contact::setEmail(const QString& em) {
    QString trimmed = Validator::trim(em);
    if (!Validator::validateEmail(trimmed))
        throw std::invalid_argument("Неверный адрес электронной почты");
    email = trimmed;
}

void Contact::setBirthDate(const QDate& bd) {
    if (!Validator::validateDate(bd))
        throw std::invalid_argument("Неверная дата рождения");
    birthDate = bd;
}

void Contact::setBirthDateFromString(const QString& bd) {
    if (!bd.isEmpty()) {
        QDate date = QDate::fromString(bd, "dd.MM.yyyy");
        if (date.isValid() && Validator::validateDate(bd)) {
            birthDate = date;
        } else {
            throw std::invalid_argument("Неверная дата рождения");
        }
    }
}

void Contact::setAddress(const QString& addr) {
    address = Validator::trim(addr);
}

void Contact::addPhoneNumber(const QString& phone) {
    QString trimmed = Validator::trim(phone);
    if (!Validator::validatePhone(trimmed))
        throw std::invalid_argument("Неверный номер телефона");
    phoneNumbers.append(trimmed);
}

void Contact::removePhoneNumber(int index) {
    if (index >= 0 && index < phoneNumbers.size()) {
        phoneNumbers.removeAt(index);
    }
}

void Contact::clearPhoneNumbers() {
    phoneNumbers.clear();
}

QString Contact::getBirthDateString() const {
    return birthDate.isValid() ? birthDate.toString("dd.MM.yyyy") : "";
}

QString Contact::getPhoneNumbersString() const {
    return phoneNumbers.join(", ");
}

// Для отображения
QString Contact::toString() const {
    QString result;
    QTextStream oss(&result);

    oss << "Имя: " << lastName << " " << firstName << " " << middleName << "\n"
        << "Email: " << email << "\n"
        << "Дата рождения: " << (birthDate.isValid() ? getBirthDateString() : "N/A") << "\n"
        << "Адрес: " << (address.isEmpty() ? "N/A" : address) << "\n"
        << "Телефон: ";

    for (int i = 0; i < phoneNumbers.size(); ++i) {
        oss << phoneNumbers[i];
        if (i != phoneNumbers.size() - 1) oss << ", ";
    }

    return result;
}

// Для сохранения в файл
QString Contact::toFileString() const {
    QString result;
    QTextStream oss(&result);

    oss << lastName << "|" << firstName << "|" << middleName << "|"
        << address << "|" << getBirthDateString() << "|" << email << "|";

    for (int i = 0; i < phoneNumbers.size(); ++i) {
        oss << phoneNumbers[i];
        if (i != phoneNumbers.size() - 1) oss << ";";
    }

    return result;
}

// Для загрузки из файла
Contact Contact::fromFileString(const QString& line) {
    QStringList tokens = line.split('|');

    if (tokens.size() < 7)
        throw std::invalid_argument("Неверный формат файла");

    Contact contact;
    contact.setLastName(tokens[0]);
    contact.setFirstName(tokens[1]);
    contact.setMiddleName(tokens[2]);
    contact.setAddress(tokens[3]);

    if (!tokens[4].isEmpty()) {
        contact.setBirthDateFromString(tokens[4]);
    }

    contact.setEmail(tokens[5]);

    QStringList phones = tokens[6].split(';', Qt::SkipEmptyParts);
    for (const QString& phone : phones) {
        contact.addPhoneNumber(phone);
    }

    return contact;
}

bool Contact::operator<(const Contact& other) const {
    return lastName.toLower() < other.lastName.toLower();
}
