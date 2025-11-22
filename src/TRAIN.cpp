#include "TRAIN.h"

TRAIN::TRAIN()
{
    //ctor
}

TRAIN::~TRAIN()
{
    //dtor
}

void TRAIN::SetDestantion(string Destination1)
{
    Destination = Destination1;
}

void TRAIN::SetTrainNumber(int TrainNumber1)
{
    TrainNumber = TrainNumber1;
}

void TRAIN::SetTime(int hours; int minutes)
{
    if(hours < 24 && minutes < 60)
    {
        Time DepartureTime1 = Time(hours, minutes);
    }
    else
    {
        cout << "Не верный формат вермени" << endl;
    }
}

string TRAIN::GetDestination()
{
    return Destination;
}

int TRAIN::TrainNumber()
{
    return TrainNumber;
}

Time TRAIN::GetDepartureTime()
{
    return DepartureTime;
}
