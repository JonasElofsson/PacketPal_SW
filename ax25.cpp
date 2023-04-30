#include "ax25.h"

AX25::AX25(QObject *parent) : QObject(parent)
{

}


Node::Node()
{
    C = 0;
    SSID = 0;
    for(int i = 0; i < 7; i++)
    {
        ID[i] = 0;
    }
}

Packet::Packet()
{
    KISS_port = 0;
    Sender = (Node*)0;
    Receiver = (Node*)0;
    NoOfRepeaters = 0;
    FrameType = 0;

    NR = 0;
    NS = 0;
    SS = 0;
    MM = 0;
    MMM = 0;
    P = 0;
    PID = 0;
}

Packet::~Packet()
{
    if(Sender) delete(Sender);
    if(Receiver) delete(Receiver);
    for(int i = 0; i < NoOfRepeaters; i++)
    {
        if(Repeaters[i]) delete(Repeaters[i]);
    }
}

int Packet::Parse(QByteArray QBA)
{
    unsigned int pos = 0;
    unsigned int cnt = 0;
    //Get the KISS port
    KISS_port = (QBA[0] & 0xF0) >> 4;
    pos++;

    //get Receiver
    Receiver = new Node();
    for(cnt = 0; cnt < 6; cnt++)
    {
        if((QBA[pos] & 0xFE) != 0x40)
        {
            Receiver->ID[cnt] = QBA[pos] >> 1;
        }
        pos++;
    }

    Receiver->C = QBA[pos] & 0x80 >> 7;
    Receiver->SSID = (QBA[pos] & 0x1E) >> 1;
    pos++;

    //get Sender
    Sender = new Node();
    for(cnt = 0; cnt < 6; cnt++)
    {
        if((QBA[pos] & 0xFE) != 0x40)
        {
            Sender->ID[cnt] = QBA[pos] >> 1;
        }
        pos++;
    }

    Sender->C = QBA[pos] & 0x80 >> 7;
    Sender->SSID = (QBA[pos] & 0x1E) >> 1;

    NoOfRepeaters = 0;

    while((QBA[pos] & 0x01) == 0) //Get repeaters?
    {
        pos++;

        Repeaters[NoOfRepeaters] = new Node();
        for(cnt = 0; cnt < 6; cnt++)
        {
            if((QBA[pos] & 0xFE) != 0x40)
            {
                Repeaters[NoOfRepeaters]->ID[cnt] = QBA[pos] >> 1;
            }
            pos++;
        }

        Repeaters[NoOfRepeaters]->C = QBA[pos] & 0x80 >> 7;
        Repeaters[NoOfRepeaters]->SSID = (QBA[pos] & 0x1E) >> 1;
    }

    pos++;

    //What kind of frame?

    if((QBA[pos] & 0x01) == 0) FrameType = FT_I;
    else if((QBA[pos] & 0x02) == 0) FrameType = FT_S;
    else FrameType = FT_U;

    switch(FrameType)
    {
        case FT_I:
            NS = (QBA[pos] >> 1) & 0x07;
            P = (QBA[pos] >> 4) & 0x01;
            NR = (QBA[pos] >> 5) & 0x07;

            pos++;

            PID = QBA[pos];
            if ((PID == 0xFF) || (PID == 0x08)) pos++; //Escape character..?

        break;

        case FT_S:
            SS = (QBA[pos] >> 2) & 0x03;
            P = (QBA[pos] >> 4) & 0x01;
            NR = (QBA[pos] >> 5) & 0x07;
        break;

        case FT_U:
            MM = (QBA[pos] >> 2) & 0x03;
            P = (QBA[pos] >> 4) & 0x01;
            MMM = (QBA[pos] >> 5) & 0x07;
        break;
    }



    return 1;
}

char* Packet::SS_Text()
{
    if(SS == 0) return "Receive Ready";
    if(SS == 1) return "Receive Not Ready";
    if(SS == 2) return "Reject";
    if(SS == 3) return "Selective Reject";

    return "Unknown code.";
}

char *Packet::U_Text()
{
    if(MMM == 3 && MM == 3) return "SABME, Set Async Balanced Mode";
    if(MMM == 1 && MM == 3) return "SABM, Set Async Balanced Mode";
    if(MMM == 2 && MM == 0) return "DISC, Disconnect";
    if(MMM == 0 && MM == 3) return "DM, Disconnect Mode";
    if(MMM == 3 && MM == 0) return "UA, Unnumbered Acknowledge";
    if(MMM == 4 && MM == 1) return "FRMR, Frame Reject";
    if(MMM == 0 && MM == 0) return "UI, Unnumbered Information";
    if(MMM == 5 && MM == 3) return "XID, Exchange Identification";
    if(MMM == 7 && MM == 0) return "TEST, Test";

    return "Unknown code.";
}

char *Packet::PID_Text()
{
    if(PID & 0x20 == 0x10) return "AX.25 layer 3 implemented";
    if(PID & 0x20 == 0x20) return "AX.25 layer 3 implemented";
    if(PID == 0x01) return "ISO 8208/CCITT X.25 PLP";
    if(PID == 0x06) return "Compressed TCP/IP packet";
    if(PID == 0x07) return "Uncompressed TCP/IP packet";
    if(PID == 0x08) return "Segmentation fragment";
    if(PID == 0xC3) return "TEXNET datagram protocol";
    if(PID == 0xC4) return "Link Quality Protocol";
    if(PID == 0xCA) return "Appletalk";
    if(PID == 0xCB) return "Appletalk ARP";
    if(PID == 0xCC) return "ARPA Internet Protocol";
    if(PID == 0xCD) return "ARPA Adress resolution";
    if(PID == 0xCE) return "FlexNet";
    if(PID == 0xCF) return "NET/ROM";
    if(PID == 0xF0) return "No layer 3 protocol implemented";
    if(PID == 0xFF) return "Escape character 0xFF";
    if(PID == 0x08) return "Escape character 0x08";

    return "PID not known";
}



