#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    trem1 = new Trem(1,100,270); // Verde     - triângulo superior-esquerdo (nasce no vértice esquerdo)
    trem2 = new Trem(2,350,20);  // Vermelho  - retângulo central superior (nasce no canto superior esquerdo)
    trem3 = new Trem(3,900,270); // Azul      - triângulo superior-direito (nasce no vértice direito)
    trem4 = new Trem(4,100,270); // Laranja   - triângulo inferior-esquerdo (nasce no vértice esquerdo)
    trem5 = new Trem(5,350,520); // Ciano     - retângulo central inferior (nasce no canto inferior esquerdo)
    trem6 = new Trem(6,900,270); // Roxo      - triângulo inferior-direito (nasce no vértice direito)


    connect(trem1,SIGNAL(updateGUI(int,int,int)),SLOT(updateInterface(int,int,int)));
    connect(trem2,SIGNAL(updateGUI(int,int,int)),SLOT(updateInterface(int,int,int)));
    connect(trem3,SIGNAL(updateGUI(int,int,int)),SLOT(updateInterface(int,int,int)));
    connect(trem4,SIGNAL(updateGUI(int,int,int)),SLOT(updateInterface(int,int,int)));
    connect(trem5,SIGNAL(updateGUI(int,int,int)),SLOT(updateInterface(int,int,int)));
    connect(trem6,SIGNAL(updateGUI(int,int,int)),SLOT(updateInterface(int,int,int)));

    connect(QCoreApplication::instance(), &QCoreApplication::aboutToQuit, this, &MainWindow::onAboutToQuit);

    init();
}

//executada quando o sinal UPDATEGUI for emitido
void MainWindow::updateInterface(int id, int x, int y){

    switch(id){
    case 1: //posição do objeto da tela (quadrado) que representa o trem1 (Verde)
        ui->label_trem1->setGeometry(x-7,y-6,14,12);
        break;
    case 2: // posição do objeto da tela (quadrado) que representa o trem2 (Vermelho)
        ui->label_trem2->setGeometry(x-7,y-6,14,12);
        break;
    case 3: //posição do objeto da tela (quadrado) que representa o trem3 (Azul)
        ui->label_trem3->setGeometry(x-7,y-6,14,12);
        break;
    case 4: //posição do objeto da tela (quadrado) que representa o trem4 (Laranja)
        ui->label_trem4->setGeometry(x-7,y-6,14,12);
        break;
    case 5: //posição do objeto da tela (quadrado) que representa o trem5 (Ciano)
        ui->label_trem5->setGeometry(x-7,y-6,14,12);
        break;
    case 6: //posição do objeto da tela (quadrado) que representa o trem6 (Roxo)
        ui->label_trem6->setGeometry(x-7,y-6,14,12);
        break;
    default:
        break;
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

/*
 * Ao iniciar, trens começam execução
 */
void MainWindow::init()
{
    trem1->start();
    trem2->start();
    trem3->start();
    trem4->start();
    trem5->start();
    trem6->start();
}

void MainWindow::onAboutToQuit() {
    QMessageBox::information(this, "Fechando o Programa", "O programa foi encerrado com sucesso!");

    trem1->desbloquearMutexes();
}

void MainWindow::on_horizontalSlider1_valueChanged(int value)
{
    trem1->atualizarVelocidade(value);
    trem1->startTrem();
}

void MainWindow::on_horizontalSlider2_valueChanged(int value)
{
    trem2->atualizarVelocidade(value);
    trem2->startTrem();
}

void MainWindow::on_horizontalSlider3_valueChanged(int value)
{
    trem3->atualizarVelocidade(value);
    trem3->startTrem();
}

void MainWindow::on_horizontalSlider4_valueChanged(int value)
{
    trem4->atualizarVelocidade(value);
    trem4->startTrem();
}

void MainWindow::on_horizontalSlider5_valueChanged(int value)
{
    trem5->atualizarVelocidade(value);
    trem5->startTrem();
}

void MainWindow::on_horizontalSlider6_valueChanged(int value)
{
    trem6->atualizarVelocidade(value);
    trem6->startTrem();
}
