QT += widgets
TEMPLATE = app
CONFIG += c++17

SOURCES += main.cpp \
           mainwindow.cpp \
           Book.cpp \
           Member.cpp \
           Rental.cpp \
           BookRentalSystem.cpp \
           BookDialog.cpp \
           MemberDialog.cpp

HEADERS += mainwindow.h \
           Book.h \
           Member.h \
           Rental.h \
           BookRentalSystem.h \
           BookDialog.h \
           MemberDialog.h

RESOURCES += style.qrc
