#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setFixedSize(457, 600);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::paintEvent(QPaintEvent *event)
{

    QPainter painter(this);

    // Cargar la imagen original
    QImage imagenOriginal("C:/Users/antra/OneDrive/Documentos/Codigo en visualstudio/cutie/tareados/Pixar_UP.png");

    if (imagenOriginal.isNull()) {
        painter.drawText(10, 20, "Error: No se encontró la imagen");
        return;
    }

    QSize tamanoDestino(457, 600);

    // Escalado
    QImage imagenEscalada = imagenOriginal.scaled(tamanoDestino, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);


    // Se utiliza un vector de QColor como buffer
    std::vector<QColor> arregloMemoria(tamanoDestino.width() * tamanoDestino.height());

    // Color nuevo
    QColor colorBusqueda(65, 142, 202);
    QColor colorNuevo(245, 0, 135);

    // array y cambio de color
    for (int y = 0; y < tamanoDestino.height(); ++y) {
        for (int x = 0; x < tamanoDestino.width(); ++x) {
            QColor colorActual = imagenEscalada.pixelColor(x, y);

            if (colorActual == colorBusqueda) {
                colorActual = colorNuevo;
            }

            arregloMemoria[y * tamanoDestino.width() + x] = colorActual;
        }
    }

    // la imagen se ajusta
    QImage imagenFinal(tamanoDestino, QImage::Format_RGB32);
    for (int y = 0; y < tamanoDestino.height(); ++y) {
        for (int x = 0; x < tamanoDestino.width(); ++x) {
            imagenFinal.setPixelColor(x, y, arregloMemoria[y * tamanoDestino.width() + x]);
        }
    }
    QPixmap pixmapFinal = QPixmap::fromImage(imagenFinal);

    QRect rectDestino(0, 0, tamanoDestino.width(), tamanoDestino.height());

    painter.drawPixmap(rectDestino, pixmapFinal);
}
