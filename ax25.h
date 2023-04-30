#ifndef AX25_H
#define AX25_H

#include <QObject>

#define FT_I 0 //I frame
#define FT_S 1 //S frame
#define FT_U 2 //U frame

//char* _S_SS[4] = {"Receive Ready", "Receive Not Ready", "Reject", "Selective Reject"};

class Node
{
public:
    char ID[7];
    char C;
    char SSID;

    Node();
};

class Packet
{
public:
    short KISS_port;
    Node* Sender;
    Node* Receiver;
    Node* Repeaters[256];
    int NoOfRepeaters;
    char FrameType;
    char NR;
    char NS;
    char SS;
    char MM;
    char MMM;
    char P;
    char PID;

    Packet();
    ~Packet();
    int Parse(QByteArray QBA);

    char* SS_Text();
    char* U_Text();
    char* PID_Text();

};

class AX25 : public QObject
{
    Q_OBJECT
    public:
    explicit AX25(QObject *parent = nullptr);


//signals:

};

#endif // AX25_H
