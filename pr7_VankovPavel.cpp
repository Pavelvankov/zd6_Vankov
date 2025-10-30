#include <iostream>
#include <conio.h>
#include <windows.h>
using namespace std;

struct EventSystem {
    void (*handlers[100])();
    int count = 0;
    int maxHandlers = 100;

    void (*handlersArgs[100])(const string& message);
    int countArgs = 0;
    int maxHandlersArgs = 100;
};


void registerHandler(EventSystem& system, void (*handler)()) {
    if (system.count < system.maxHandlers) {
        system.handlers[system.count++] = handler;
    }
    else {
        cout << "Слишком много обработчиков без аргументов!" << endl;
    }
}


void registerHandlerArgs(EventSystem& system, void (*handler)(const string& message)) {
    if (system.countArgs < system.maxHandlersArgs) {
        system.handlersArgs[system.countArgs++] = handler;
    }
    else {
        cout << "Слишком много обработчиков с аргументами!" << endl;
    }
}


void setMaxHandlers(EventSystem& system, int newMax) {
    system.maxHandlers = newMax;
    system.maxHandlersArgs = newMax;
    cout << "Максимальное число обработчиков установлено: " << newMax << endl;
}


void triggerEvent(const EventSystem& system, const string& message = "") {
    cout << "\nВыполняются события без аргументов " << system.count << ":" << endl;
    for (int i = 0; i < system.count; i++) {
        system.handlers[i]();
    }

    cout << "\nВыполняются события с аргументами " << system.countArgs << ":" << endl;
        for (int i = 0; i < system.countArgs; i++) {
            system.handlersArgs[i](message);
        }
}


void onUserLogin() {
    cout << "Пользователь вошёл в систему!" << endl;
}

void onUserLogout() {
    cout << "Пользователь вышел из системы!" << endl;
}

void onError() {
    cout << "Произошла ошибка!" << endl;
}

void welcomeMessage(const string& message) {
    cout << "Добро пожаловать, " << message << endl;
}

void helloMessage(const string& message) {
    cout << "  Привет, " << message << endl;
}


void bayMessage(const string& message) {
    cout << "  Пока, " << message << endl;
}

void nameMessage(const string& message) {
    cout << "Имя: " << message << endl;
}

void emailMessage(const string& message) {
    cout << "Email: " << message << endl;
}


int main() {
    setlocale(0, "rus");
    EventSystem system;


    setMaxHandlers(system, 2);

    cout << "\nДобавление обработчиков без аргументов:" << endl;
    registerHandler(system, onUserLogin);
    registerHandler(system, onUserLogout);
    registerHandler(system, onError);

    cout << "\nДобавление обработчиков с аргументами:" << endl;
    registerHandlerArgs(system, welcomeMessage);
    registerHandlerArgs(system, helloMessage);
    registerHandlerArgs(system, bayMessage);
    registerHandlerArgs(system, nameMessage);
    registerHandlerArgs(system, emailMessage);

    cout << "\nДобавлено " << system.countArgs << " обработчиков с аргументами лимит = " << system.maxHandlersArgs << endl;
    triggerEvent(system, "Павел");
}
