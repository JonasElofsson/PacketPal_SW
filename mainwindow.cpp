#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "KISS_interface.h"
#include "ax25.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->TB_info->append("Application starting...");

    aKISS = new KISS("127.0.0.1", 8001);

    QObject::connect(aKISS, SIGNAL(frame_received(QByteArray*)), this, SLOT(New_KISS_frame(QByteArray*)));

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::New_KISS_frame(QByteArray *QBA)
{
    Packet* P = new Packet();

    P->Parse(*QBA);
    //delete QBA;

    qDebug("**** Packet received ****");
    qDebug("From:%s", P->Sender->ID);
    qDebug("To  :%s", P->Receiver->ID);
    for(int i = 0; i < P->NoOfRepeaters; i++)
    {
        qDebug("Repeater %d:%s", i, P->Repeaters[i]->ID);
    }

    switch(P->FrameType)
    {
        case FT_I:
            qDebug("I-Frame, N(S):%i, P:%i, N(R):%i", P->NS, P->P, P->NR);
            qDebug("PID:%s", P->PID_Text());
        break;

        case FT_S:
            qDebug("S-Frame, SS:%i, P:%i, N(R):%i", P->SS, P->P, P->NR);
            qDebug("SS:%s", P->SS_Text());
        break;

        case FT_U:
            qDebug("U-Frame, MM:%i, P:%i, MMM:%i", P->MM, P->P, P->MMM);
            qDebug("Info:%s", P->U_Text());
    }


    qDebug("**** END ****");

    //delete P;
}

