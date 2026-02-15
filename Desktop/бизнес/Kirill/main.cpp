#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QGroupBox>
#include <QTabWidget>
#include <QSpinBox>
#include <QCheckBox>
#include <QFileDialog>
#include <QInputDialog>
#include <QHeaderView>
#include <QAction>
#include <QRandomGenerator>
#include <QClipboard>
#include <QTimer>

#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>
#include "nlohmann/json.hpp"

using json = nlohmann::json;

class Encryptor {
private:
    std::string key;

    // Преобразование строки в шестнадцатеричный формат
    std::string toHex(const std::string& input) {
        static const char* hexChars = "0123456789ABCDEF";
        std::string result;
        result.reserve(input.size() * 2);
        for (unsigned char c : input) {
            result.push_back(hexChars[c >> 4]);
            result.push_back(hexChars[c & 15]);
        }
        return result;
    }

    // Преобразование из шестнадцатеричного формата в строку
    std::string fromHex(const std::string& input) {
        std::string result;
        result.reserve(input.size() / 2);
        for (size_t i = 0; i < input.size(); i += 2) {
            char byte = 0;
            if (input[i] >= '0' && input[i] <= '9')
                byte = (input[i] - '0') << 4;
            else if (input[i] >= 'A' && input[i] <= 'F')
                byte = (input[i] - 'A' + 10) << 4;
            else if (input[i] >= 'a' && input[i] <= 'f')
                byte = (input[i] - 'a' + 10) << 4;

            if (input[i+1] >= '0' && input[i+1] <= '9')
                byte |= (input[i+1] - '0');
            else if (input[i+1] >= 'A' && input[i+1] <= 'F')
                byte |= (input[i+1] - 'A' + 10);
            else if (input[i+1] >= 'a' && input[i+1] <= 'f')
                byte |= (input[i+1] - 'a' + 10);

            result.push_back(byte);
        }
        return result;
    }

public:
    Encryptor(const std::string& encryptionKey) : key(encryptionKey) {}

    std::string encrypt(const std::string& data) {
        std::string result = data;
        for (size_t i = 0; i < data.size(); i++) {
            result[i] = data[i] ^ key[i % key.size()];
        }
        return toHex(result);
    }

    std::string decrypt(const std::string& data) {
        std::string binary = fromHex(data);
        std::string result = binary;
        for (size_t i = 0; i < binary.size(); i++) {
            result[i] = binary[i] ^ key[i % key.size()];
        }
        return result;
    }
};

class PasswordEntry {
private:
    std::string service; // не шифруется
    std::string login;   // шифруется
    std::string password; // шифруется
    std::string notes;   // шифруется

public:
    PasswordEntry(const std::string& srv, const std::string& lgn,
                  const std::string& pwd, const std::string& nts)
        : service(srv), login(lgn), password(pwd), notes(nts) {}

    // Геттеры
    std::string getService() const { return service; }
    std::string getLogin() const { return login; }
    std::string getPassword() const { return password; }
    std::string getNotes() const { return notes; }

    // Сеттеры для редактирования
    void setLogin(const std::string& lgn) { login = lgn; }
    void setPassword(const std::string& pwd) { password = pwd; }
    void setNotes(const std::string& nts) { notes = nts; }

    // Для сериализации/десериализации
    json toJson(Encryptor& encryptor) const {
        json j;
        j["Service"] = service;
        j["Login"] = encryptor.encrypt(login);
        j["Password"] = encryptor.encrypt(password);
        j["Notes"] = encryptor.encrypt(notes);
        return j;
    }

    static PasswordEntry fromJson(const json& j, Encryptor& encryptor) {
        std::string srv = j["Service"];
        std::string lgn = encryptor.decrypt(j["Login"]);
        std::string pwd = encryptor.decrypt(j["Password"]);
        std::string nts = encryptor.decrypt(j["Notes"]);
        return PasswordEntry(srv, lgn, pwd, nts);
    }
};

class PasswordManager : public QObject {
    Q_OBJECT

private:
    std::vector<PasswordEntry> entries;
    std::string filename;
    Encryptor encryptor;

public:
    PasswordManager(const std::string& file, const std::string& key)
        : filename(file), encryptor(key) {
        loadEntries();
    }

    const std::vector<PasswordEntry>& getEntries() const {
        return entries;
    }

    void addEntry(const PasswordEntry& entry) {
        entries.push_back(entry);
        saveEntries();
    }

    void removeEntry(const std::string& service) {
        auto it = std::find_if(entries.begin(), entries.end(),
                               [&service](const PasswordEntry& entry) {
                                   return entry.getService() == service;
                               });
        if (it != entries.end()) {
            entries.erase(it);
            saveEntries();
        }
    }

    PasswordEntry* findEntry(const std::string& service) {
        auto it = std::find_if(entries.begin(), entries.end(),
                               [&service](const PasswordEntry& entry) {
                                   return entry.getService() == service;
                               });
        if (it != entries.end()) {
            return &(*it);
        }
        return nullptr;
    }

    bool editEntry(const std::string& service, const std::string& login,
                   const std::string& password, const std::string& notes) {
        auto it = std::find_if(entries.begin(), entries.end(),
                               [&service](const PasswordEntry& entry) {
                                   return entry.getService() == service;
                               });
        if (it != entries.end()) {
            it->setLogin(login);
            it->setPassword(password);
            it->setNotes(notes);
            saveEntries();
            return true;
        }
        return false;
    }

    Encryptor& getEncryptor() {
        return encryptor;
    }

private:
    void loadEntries() {
        try {
            std::ifstream file(filename);
            if (file.is_open()) {
                json j;
                file >> j;
                entries.clear();
                for (const auto& entryJson : j) {
                    entries.push_back(PasswordEntry::fromJson(entryJson, encryptor));
                }
            }
        } catch (const std::exception& e) {
            QMessageBox::critical(nullptr, "Ошибка", QString("Ошибка загрузки записей: %1").arg(e.what()));
        }
    }

    void saveEntries() {
        try {
            json j = json::array();
            for (const auto& entry : entries) {
                j.push_back(entry.toJson(encryptor));
            }
            std::ofstream file(filename);
            file << j.dump(4); // Отступ 4 пробела для читаемости
        } catch (const std::exception& e) {
            QMessageBox::critical(nullptr, "Ошибка", QString("Ошибка сохранения записей: %1").arg(e.what()));
        }
    }
};

class PasswordGeneratorDialog : public QDialog {
    Q_OBJECT

private:
    QLineEdit *passwordEdit;
    QSpinBox *lengthSpinBox;
    QCheckBox *upperCaseCheckBox;
    QCheckBox *lowerCaseCheckBox;
    QCheckBox *digitsCheckBox;
    QCheckBox *specialCharsCheckBox;

public:
    PasswordGeneratorDialog(QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("Генератор паролей");
        setMinimumWidth(300);

        QVBoxLayout *mainLayout = new QVBoxLayout(this);

        // Настройки генератора
        QGroupBox *settingsGroup = new QGroupBox("Настройки");
        QFormLayout *settingsLayout = new QFormLayout;

        lengthSpinBox = new QSpinBox;
        lengthSpinBox->setRange(4, 64);
        lengthSpinBox->setValue(12);
        settingsLayout->addRow("Длина пароля:", lengthSpinBox);

        upperCaseCheckBox = new QCheckBox("Включить (A-Z)");
        upperCaseCheckBox->setChecked(true);
        lowerCaseCheckBox = new QCheckBox("Включить (a-z)");
        lowerCaseCheckBox->setChecked(true);
        digitsCheckBox = new QCheckBox("Включить (0-9)");
        digitsCheckBox->setChecked(true);
        specialCharsCheckBox = new QCheckBox("Включить (!@#$%^&*)");
        specialCharsCheckBox->setChecked(true);

        QVBoxLayout *checkboxLayout = new QVBoxLayout;
        checkboxLayout->addWidget(upperCaseCheckBox);
        checkboxLayout->addWidget(lowerCaseCheckBox);
        checkboxLayout->addWidget(digitsCheckBox);
        checkboxLayout->addWidget(specialCharsCheckBox);

        settingsLayout->addRow("Символы:", new QWidget);
        settingsLayout->addRow("", checkboxLayout);

        settingsGroup->setLayout(settingsLayout);
        mainLayout->addWidget(settingsGroup);

        // Поле вывода пароля
        QGroupBox *resultGroup = new QGroupBox("Сгенерированный пароль");
        QVBoxLayout *resultLayout = new QVBoxLayout;

        passwordEdit = new QLineEdit;
        passwordEdit->setReadOnly(true);
        resultLayout->addWidget(passwordEdit);

        QPushButton *generateButton = new QPushButton("Сгенерировать");
        connect(generateButton, &QPushButton::clicked, this, &PasswordGeneratorDialog::generatePassword);
        resultLayout->addWidget(generateButton);

        QPushButton *copyButton = new QPushButton("Копировать");
        connect(copyButton, &QPushButton::clicked, this, &PasswordGeneratorDialog::copyPassword);
        resultLayout->addWidget(copyButton);

        resultGroup->setLayout(resultLayout);
        mainLayout->addWidget(resultGroup);

        // Кнопки ОК и Отмена
        QHBoxLayout *buttonLayout = new QHBoxLayout;
        QPushButton *okButton = new QPushButton("OK");
        connect(okButton, &QPushButton::clicked, this, &PasswordGeneratorDialog::accept);
        QPushButton *cancelButton = new QPushButton("Отмена");
        connect(cancelButton, &QPushButton::clicked, this, &PasswordGeneratorDialog::reject);

        buttonLayout->addWidget(okButton);
        buttonLayout->addWidget(cancelButton);

        mainLayout->addLayout(buttonLayout);

        // Генерируем пароль при открытии окна
        QTimer::singleShot(0, this, &PasswordGeneratorDialog::generatePassword);
    }

    QString getPassword() const {
        return passwordEdit->text();
    }

public slots:
    void generatePassword() {
        int length = lengthSpinBox->value();

        QString characters;
        if (upperCaseCheckBox->isChecked()) characters += "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        if (lowerCaseCheckBox->isChecked()) characters += "abcdefghijklmnopqrstuvwxyz";
        if (digitsCheckBox->isChecked()) characters += "0123456789";
        if (specialCharsCheckBox->isChecked()) characters += "!@#$%^&*()_+-=[]{}|;:,.<>?";

        if (characters.isEmpty()) {
            QMessageBox::warning(this, "Предупреждение", "Выберите хотя бы один тип символов");
            return;
        }

        QString password;
        for (int i = 0; i < length; ++i) {
            int index = QRandomGenerator::global()->bounded(characters.length());
            password.append(characters.at(index));
        }

        passwordEdit->setText(password);
    }

    void copyPassword() {
        QApplication::clipboard()->setText(passwordEdit->text());
        QMessageBox::information(this, "Информация", "Пароль скопирован в буфер обмена");
    }
};

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    PasswordManager *manager;
    QTabWidget *tabWidget;
    QTableWidget *tableWidget;
    QLineEdit *searchLineEdit;
    QLineEdit *serviceLineEdit;
    QLineEdit *loginLineEdit;
    QLineEdit *passwordLineEdit;
    QTextEdit *notesTextEdit;
    QPushButton *showPasswordButton;
    QCheckBox *showAllPasswordsCheckBox;  // Новый чекбокс для показа всех паролей

public:
    MainWindow(QWidget *parent = nullptr) : QMainWindow(parent) {
        setWindowTitle("Менеджер паролей");
        resize(800, 600);

        // Запрос ключа шифрования
        bool ok;
        QString key = QInputDialog::getText(this, "Ключ шифрования",
                                            "Введите ключ шифрования:",
                                            QLineEdit::Password, "", &ok);
        if (!ok || key.isEmpty()) {
            QMessageBox::critical(this, "Ошибка", "Ключ шифрования обязателен");
            QTimer::singleShot(0, this, &QWidget::close);
            return;
        }

        // Создание менеджера паролей
        manager = new PasswordManager("passwords.json", key.toStdString());

        // Создание центрального виджета
        QWidget *centralWidget = new QWidget;
        setCentralWidget(centralWidget);

        QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

        // Создание вкладок
        tabWidget = new QTabWidget;
        mainLayout->addWidget(tabWidget);

        // Вкладка списка паролей
        QWidget *listTab = new QWidget;
        QVBoxLayout *listLayout = new QVBoxLayout(listTab);

        // Поле поиска
        QHBoxLayout *searchLayout = new QHBoxLayout;
        searchLayout->addWidget(new QLabel("Поиск:"));
        searchLineEdit = new QLineEdit;
        connect(searchLineEdit, &QLineEdit::textChanged, this, &MainWindow::filterPasswords);
        searchLayout->addWidget(searchLineEdit);
        listLayout->addLayout(searchLayout);

        // Таблица паролей
        tableWidget = new QTableWidget(0, 4);
        tableWidget->setHorizontalHeaderLabels({"Сервис", "Логин", "Пароль", "Заметки"});
        tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
        connect(tableWidget, &QTableWidget::cellDoubleClicked, this, &MainWindow::editPassword);
        listLayout->addWidget(tableWidget);

        // Чекбокс "Показать все пароли"
        showAllPasswordsCheckBox = new QCheckBox("Показать все пароли");
        connect(showAllPasswordsCheckBox, &QCheckBox::toggled, this, &MainWindow::togglePasswordsVisibility);
        listLayout->addWidget(showAllPasswordsCheckBox);

        // Кнопки действий
        QHBoxLayout *actionsLayout = new QHBoxLayout;
        QPushButton *addButton = new QPushButton("Добавить");
        connect(addButton, &QPushButton::clicked, this, &MainWindow::showAddTab);
        actionsLayout->addWidget(addButton);

        QPushButton *editButton = new QPushButton("Редактировать");
        connect(editButton, &QPushButton::clicked, this, &MainWindow::editSelectedPassword);
        actionsLayout->addWidget(editButton);

        QPushButton *deleteButton = new QPushButton("Удалить");
        connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deletePassword);
        actionsLayout->addWidget(deleteButton);

        listLayout->addLayout(actionsLayout);

        // Вкладка добавления/редактирования
        QWidget *addTab = new QWidget;
        QVBoxLayout *addLayout = new QVBoxLayout(addTab);

        QFormLayout *formLayout = new QFormLayout;

        serviceLineEdit = new QLineEdit;
        formLayout->addRow("Сервис:", serviceLineEdit);

        loginLineEdit = new QLineEdit;
        formLayout->addRow("Логин:", loginLineEdit);

        QHBoxLayout *passwordLayout = new QHBoxLayout;
        passwordLineEdit = new QLineEdit;
        passwordLineEdit->setEchoMode(QLineEdit::Password);
        passwordLayout->addWidget(passwordLineEdit);

        showPasswordButton = new QPushButton("Показать");
        showPasswordButton->setCheckable(true);
        connect(showPasswordButton, &QPushButton::toggled, this, &MainWindow::togglePasswordVisibility);
        passwordLayout->addWidget(showPasswordButton);

        QPushButton *generateButton = new QPushButton("Сгенерировать");
        connect(generateButton, &QPushButton::clicked, this, &MainWindow::generatePassword);
        passwordLayout->addWidget(generateButton);

        formLayout->addRow("Пароль:", passwordLayout);

        notesTextEdit = new QTextEdit;
        formLayout->addRow("Заметки:", notesTextEdit);

        addLayout->addLayout(formLayout);

        QHBoxLayout *addButtonsLayout = new QHBoxLayout;
        QPushButton *saveButton = new QPushButton("Сохранить");
        connect(saveButton, &QPushButton::clicked, this, &MainWindow::savePassword);
        addButtonsLayout->addWidget(saveButton);

        QPushButton *cancelButton = new QPushButton("Отмена");
        connect(cancelButton, &QPushButton::clicked, this, &MainWindow::resetAddForm);
        addButtonsLayout->addWidget(cancelButton);

        addLayout->addLayout(addButtonsLayout);

        // Добавление вкладок
        tabWidget->addTab(listTab, "Список паролей");
        tabWidget->addTab(addTab, "Добавить/Редактировать");

        // Загрузка паролей
        refreshPasswordList();
    }

private slots:
    void refreshPasswordList() {
        tableWidget->setRowCount(0);

        const auto& entries = manager->getEntries();
        tableWidget->setRowCount(entries.size());

        for (size_t i = 0; i < entries.size(); ++i) {
            const auto& entry = entries[i];

            QTableWidgetItem *serviceItem = new QTableWidgetItem(QString::fromStdString(entry.getService()));
            tableWidget->setItem(i, 0, serviceItem);

            QTableWidgetItem *loginItem = new QTableWidgetItem(QString::fromStdString(entry.getLogin()));
            tableWidget->setItem(i, 1, loginItem);

            // Маскируем пароль звездочками или показываем реальный пароль в зависимости от состояния чекбокса
            QString password = QString::fromStdString(entry.getPassword());
            QString displayPassword = showAllPasswordsCheckBox->isChecked() ?
                                          password : QString(password.length(), '*');
            QTableWidgetItem *passwordItem = new QTableWidgetItem(displayPassword);
            passwordItem->setData(Qt::UserRole, password); // Сохраняем реальный пароль в данных элемента
            tableWidget->setItem(i, 2, passwordItem);

            // Сокращаем заметки для отображения в таблице
            QString notes = QString::fromStdString(entry.getNotes());
            if (notes.length() > 30) {
                notes = notes.left(30) + "...";
            }
            QTableWidgetItem *notesItem = new QTableWidgetItem(notes);
            notesItem->setData(Qt::UserRole, QString::fromStdString(entry.getNotes()));
            tableWidget->setItem(i, 3, notesItem);
        }
    }

    // Новый метод для переключения видимости паролей
    void togglePasswordsVisibility(bool show) {
        for (int row = 0; row < tableWidget->rowCount(); ++row) {
            if (show) {
                // Показываем реальный пароль
                QString password = tableWidget->item(row, 2)->data(Qt::UserRole).toString();
                tableWidget->item(row, 2)->setText(password);
            } else {
                // Скрываем пароль звездочками
                QString password = tableWidget->item(row, 2)->data(Qt::UserRole).toString();
                QString maskedPassword = QString(password.length(), '*');
                tableWidget->item(row, 2)->setText(maskedPassword);
            }
        }
    }

    void filterPasswords(const QString &text) {
        for (int i = 0; i < tableWidget->rowCount(); ++i) {
            bool match = false;
            for (int j = 0; j < tableWidget->columnCount(); ++j) {
                QTableWidgetItem *item = tableWidget->item(i, j);
                if (item && item->text().contains(text, Qt::CaseInsensitive)) {
                    match = true;
                    break;
                }
            }
            tableWidget->setRowHidden(i, !match);
        }
    }

    void showAddTab() {
        resetAddForm();
        tabWidget->setCurrentIndex(1);
    }

    void savePassword() {
        QString service = serviceLineEdit->text().trimmed();
        QString login = loginLineEdit->text().trimmed();
        QString password = passwordLineEdit->text();
        QString notes = notesTextEdit->toPlainText().trimmed();

        if (service.isEmpty()) {
            QMessageBox::warning(this, "Предупреждение", "Поле 'Сервис' обязательно для заполнения");
            return;
        }

        // Проверка на редактирование существующей записи
        PasswordEntry* existingEntry = manager->findEntry(service.toStdString());
        if (existingEntry) {
            int result = QMessageBox::question(this, "Редактирование",
                                               "Запись для сервиса '" + service + "' уже существует. Обновить?",
                                               QMessageBox::Yes | QMessageBox::No);
            if (result == QMessageBox::Yes) {
                manager->editEntry(service.toStdString(), login.toStdString(),
                                   password.toStdString(), notes.toStdString());
                QMessageBox::information(this, "Успех", "Запись обновлена");
            }
        } else {
            PasswordEntry newEntry(service.toStdString(), login.toStdString(),
                                   password.toStdString(), notes.toStdString());
            manager->addEntry(newEntry);
            QMessageBox::information(this, "Успех", "Запись добавлена");
        }

        refreshPasswordList();
        resetAddForm();
        tabWidget->setCurrentIndex(0);
    }

    void resetAddForm() {
        serviceLineEdit->clear();
        loginLineEdit->clear();
        passwordLineEdit->clear();
        notesTextEdit->clear();
        serviceLineEdit->setReadOnly(false);
        showPasswordButton->setChecked(false);
    }

    void deletePassword() {
        int row = tableWidget->currentRow();
        if (row >= 0) {
            QString service = tableWidget->item(row, 0)->text();

            int result = QMessageBox::question(this, "Удаление",
                                               "Вы уверены, что хотите удалить запись для '" + service + "'?",
                                               QMessageBox::Yes | QMessageBox::No);

            if (result == QMessageBox::Yes) {
                manager->removeEntry(service.toStdString());
                refreshPasswordList();
                QMessageBox::information(this, "Успех", "Запись удалена");
            }
        } else {
            QMessageBox::warning(this, "Предупреждение", "Выберите запись для удаления");
        }
    }

    void editSelectedPassword() {
        int row = tableWidget->currentRow();
        if (row >= 0) {
            editPassword(row, 0);
        } else {
            QMessageBox::warning(this, "Предупреждение", "Выберите запись для редактирования");
        }
    }

    void editPassword(int row, int column) {
        Q_UNUSED(column);

        QString service = tableWidget->item(row, 0)->text();
        QString login = tableWidget->item(row, 1)->text();
        QString password = tableWidget->item(row, 2)->data(Qt::UserRole).toString();
        QString notes = tableWidget->item(row, 3)->data(Qt::UserRole).toString();

        serviceLineEdit->setText(service);
        serviceLineEdit->setReadOnly(true); // Запрещаем менять имя сервиса при редактировании
        loginLineEdit->setText(login);
        passwordLineEdit->setText(password);
        notesTextEdit->setText(notes);

        tabWidget->setCurrentIndex(1);
    }

    void togglePasswordVisibility(bool show) {
        passwordLineEdit->setEchoMode(show ? QLineEdit::Normal : QLineEdit::Password);
    }

    void generatePassword() {
        PasswordGeneratorDialog dialog(this);
        if (dialog.exec() == QDialog::Accepted) {
            passwordLineEdit->setText(dialog.getPassword());
        }
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}

#include "main.moc"
