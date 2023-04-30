#ifndef KISS_INTERFACE_H
#define KISS_INTERFACE_H

#include <QtCore>
#include <QTcpSocket>

class KISS : public QObject
{
    Q_OBJECT
    public:
        KISS(char* IP, unsigned int PORT);

    signals:
        void frame_received(QByteArray* QBA);

    public slots:
    void onReadyRead();

    private:
        char myIP[32];
        unsigned int myPort;

        QTcpSocket *mySocket;

        void FrameDecoder(char d);

};


#endif // KISS_INTERFACE_H
