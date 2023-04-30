#include "KISS_interface.h"
#include <QDebug>

KISS::KISS(char *IP, unsigned int PORT)
{
    myPort = PORT;
    strcpy(myIP, IP);

    qDebug("KISS initiated with IP:%s and port %d.", myIP, myPort);

    mySocket = new QTcpSocket(this);

    connect(mySocket, SIGNAL(readyRead()), this, SLOT(onReadyRead()));

    mySocket->connectToHost(myIP, 8001);

}

void KISS::onReadyRead()
{
    QByteArray data = mySocket->readAll();

    for(int i = 0; i < data.length(); i++)
    {
        //qDebug("0x%02X", (char)data[i]);

        FrameDecoder((char)data[i]);

    }

    qDebug("...");
}

void KISS::FrameDecoder(char d)
{
    static char LastData = 0;
    static QByteArray* QBA = new QByteArray();
    static int ByteCounter = 0;

    if(ByteCounter == 0 && d == 0xC0)
    {
        return;
    }

    if(LastData == 0xDB) //Are we in escape mode?
    {
        if(d == 0xDC)
        {
            QBA->append(0xC0);
            ByteCounter++;
            LastData = d;
            return;
        }
        if(d == 0xDD)
        {
            QBA->append(0xDB);
            ByteCounter++;
            LastData = d;
            return;
        }
    }

    if(d == 0xDB) //FESC
    {
        LastData = d;
        return;
    }

    if(d == 0xC0) //End of frame!
    {
        emit frame_received(QBA);
        LastData = d;
        //qDebug("End of KISS frame. %d bytes.", ByteCounter);

        for(int j = 0; j < ByteCounter; j++)
        {
            //qDebug("0x%02X '%c'", (char)(*QBA)[j], (char)(*QBA)[j]);
        }
        QBA = new QByteArray();
        ByteCounter = 0;
        return;
    }


    QBA->append(d);
    ByteCounter++;
    LastData = d;
}

