#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMenu>
#include <QtWidgets/QAction>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QTableView *tableView;
    QHBoxLayout *horizontalLayout;
    QPushButton *addButton;
    QPushButton *editButton;
    QPushButton *deleteButton;
    QPushButton *searchButton;
    QLineEdit *searchLineEdit;
    QPushButton *sortButton;
    QPushButton *exitButton;
    QMenuBar *menubar;
    QMenu *menuFile;
    QMenu *menuHelp;
    QAction *actionExport;
    QAction *actionExit;
    QAction *actionAbout;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        // Базовая реализация
        centralwidget = new QWidget(MainWindow);
        verticalLayout = new QVBoxLayout(centralwidget);
        tableView = new QTableView(centralwidget);
        verticalLayout->addWidget(tableView);

        horizontalLayout = new QHBoxLayout();
        addButton = new QPushButton("Добавить", centralwidget);
        editButton = new QPushButton("Редактировать", centralwidget);
        deleteButton = new QPushButton("Удалить", centralwidget);
        searchButton = new QPushButton("Поиск", centralwidget);
        searchLineEdit = new QLineEdit(centralwidget);
        sortButton = new QPushButton("Сортировать", centralwidget);
        exitButton = new QPushButton("Выход", centralwidget);

        horizontalLayout->addWidget(addButton);
        horizontalLayout->addWidget(editButton);
        horizontalLayout->addWidget(deleteButton);
        horizontalLayout->addWidget(searchButton);
        horizontalLayout->addWidget(searchLineEdit);
        horizontalLayout->addWidget(sortButton);
        horizontalLayout->addWidget(exitButton);

        verticalLayout->addLayout(horizontalLayout);

        MainWindow->setCentralWidget(centralwidget);

        menubar = new QMenuBar(MainWindow);
        menuFile = new QMenu("Файл", menubar);
        menuHelp = new QMenu("Помощь", menubar);

        actionExport = new QAction("Экспорт", MainWindow);
        actionExit = new QAction("Выход", MainWindow);
        actionAbout = new QAction("О программе", MainWindow);

        menuFile->addAction(actionExport);
        menuFile->addSeparator();
        menuFile->addAction(actionExit);
        menuHelp->addAction(actionAbout);

        menubar->addAction(menuFile->menuAction());
        menubar->addAction(menuHelp->menuAction());

        MainWindow->setMenuBar(menubar);

        statusbar = new QStatusBar(MainWindow);
        MainWindow->setStatusBar(statusbar);
    }

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Телефонная книга", nullptr));
        addButton->setText(QCoreApplication::translate("MainWindow", "Добавить", nullptr));
        editButton->setText(QCoreApplication::translate("MainWindow", "Редактировать", nullptr));
        deleteButton->setText(QCoreApplication::translate("MainWindow", "Удалить", nullptr));
        searchButton->setText(QCoreApplication::translate("MainWindow", "Поиск", nullptr));
        sortButton->setText(QCoreApplication::translate("MainWindow", "Сортировать", nullptr));
        exitButton->setText(QCoreApplication::translate("MainWindow", "Выход", nullptr));
        menuFile->setTitle(QCoreApplication::translate("MainWindow", "Файл", nullptr));
        menuHelp->setTitle(QCoreApplication::translate("MainWindow", "Помощь", nullptr));
        actionExport->setText(QCoreApplication::translate("MainWindow", "Экспорт", nullptr));
        actionExit->setText(QCoreApplication::translate("MainWindow", "Выход", nullptr));
        actionAbout->setText(QCoreApplication::translate("MainWindow", "О программе", nullptr));
    }
};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif
