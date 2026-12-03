QT += core gui widgets testlib
CONFIG += c++17 console testcase
CONFIG -= app_bundle
SOURCES += test_label_img.cpp ../label_img.cpp ../classification_store.cpp
HEADERS += ../label_img.h ../classification_store.h
INCLUDEPATH += ..
