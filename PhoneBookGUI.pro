QT += core gui widgets
CONFIG += c++11

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    contact.cpp \
    validator.cpp \
    phonebook.cpp \
    contactdialog.cpp

HEADERS += \
    mainwindow.h \
    contact.h \
    validator.h \
    phonebook.h \
    contactdialog.h \
    ui_mainwindow.h  # Указываем существующий файл

# ВАЖНО: НИКАКИХ .ui ФАЙЛОВ ЗДЕСЬ!
# FORMS секцию полностью УДАЛИТЕ или ЗАКОММЕНТИРУЙТЕ

# Добавьте это для отключения генерации UI
CONFIG += no_ui_header_for_mainwindow

# Настройки для Windows
win32 {
    CONFIG += console
    DEFINES += QT_DEPRECATED_WARNINGS
    # Явно отключаем UIC для mainwindow
    QMAKE_UIC = echo Skipping UIC for mainwindow &&
}

# Настройки для Linux/Mac
unix {
    QMAKE_CXXFLAGS += -std=c++11
    QMAKE_UIC = echo Skipping UIC for mainwindow &&
}
