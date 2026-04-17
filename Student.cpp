#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QListWidget>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QVector>

struct Student {
    int id;
    QString name;
    int age;
};

class StudentApp : public QWidget {
    Q_OBJECT

private:
    QLineEdit *idInput, *nameInput, *ageInput;
    QListWidget *listWidget;
    QVector<Student> students;

public:
    StudentApp() {
        setWindowTitle("Student Management System");
        resize(400, 500);

        QVBoxLayout *layout = new QVBoxLayout();

        // Inputs
        layout->addWidget(new QLabel("Student ID:"));
        idInput = new QLineEdit();
        layout->addWidget(idInput);

        layout->addWidget(new QLabel("Name:"));
        nameInput = new QLineEdit();
        layout->addWidget(nameInput);

        layout->addWidget(new QLabel("Age:"));
        ageInput = new QLineEdit();
        layout->addWidget(ageInput);

        // Buttons
        QHBoxLayout *btnLayout = new QHBoxLayout();

        QPushButton *addBtn = new QPushButton("Add");
        QPushButton *displayBtn = new QPushButton("Display");
        QPushButton *deleteBtn = new QPushButton("Delete");
        QPushButton *updateBtn = new QPushButton("Update");

        btnLayout->addWidget(addBtn);
        btnLayout->addWidget(displayBtn);
        btnLayout->addWidget(deleteBtn);
        btnLayout->addWidget(updateBtn);

        layout->addLayout(btnLayout);

        // List display
        listWidget = new QListWidget();
        layout->addWidget(listWidget);

        setLayout(layout);

        // Connect buttons
        connect(addBtn, &QPushButton::clicked, this, &StudentApp::addStudent);
        connect(displayBtn, &QPushButton::clicked, this, &StudentApp::displayStudents);
        connect(deleteBtn, &QPushButton::clicked, this, &StudentApp::deleteStudent);
        connect(updateBtn, &QPushButton::clicked, this, &StudentApp::updateStudent);

        loadFromFile();
    }

    void loadFromFile() {
        QFile file("students.txt");
        if (!file.open(QIODevice::ReadOnly)) return;

        QTextStream in(&file);
        students.clear();

        while (!in.atEnd()) {
            Student s;
            in >> s.id >> s.name >> s.age;
            students.push_back(s);
        }
        file.close();
    }

    void saveToFile() {
        QFile file("students.txt");
        if (!file.open(QIODevice::WriteOnly)) return;

        QTextStream out(&file);
        for (auto &s : students) {
            out << s.id << " " << s.name << " " << s.age << "\n";
        }
        file.close();
    }

public slots:
    void addStudent() {
        Student s;
        s.id = idInput->text().toInt();
        s.name = nameInput->text();
        s.age = ageInput->text().toInt();

        students.push_back(s);
        saveToFile();

        QMessageBox::information(this, "Success", "Student Added!");
    }

    void displayStudents() {
        listWidget->clear();
        for (auto &s : students) {
            listWidget->addItem(
                QString("ID: %1 | Name: %2 | Age: %3")
                .arg(s.id).arg(s.name).arg(s.age));
        }
    }

    void deleteStudent() {
        int id = idInput->text().toInt();

        for (int i = 0; i < students.size(); i++) {
            if (students[i].id == id) {
                students.remove(i);
                saveToFile();
                QMessageBox::information(this, "Deleted", "Student Removed!");
                return;
            }
        }
        QMessageBox::warning(this, "Error", "Student Not Found!");
    }

    void updateStudent() {
        int id = idInput->text().toInt();

        for (auto &s : students) {
            if (s.id == id) {
                s.name = nameInput->text();
                s.age = ageInput->text().toInt();
                saveToFile();
                QMessageBox::information(this, "Updated", "Student Updated!");
                return;
            }
        }
        QMessageBox::warning(this, "Error", "Student Not Found!");
    }
};

#include "Student.moc"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    StudentApp window;
    window.show();

    return app.exec();
}