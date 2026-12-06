#include <QApplication>
#include <QWidget>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle(QStringLiteral("Менеджер задач и заметок"));
    window.resize(760, 460);
    window.show();

    return app.exec();
}