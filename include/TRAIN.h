#ifndef TRAIN_H
#define TRAIN_H

using namespace std;

class TRAIN
{
    public:
        TRAIN();
        virtual ~TRAIN();

        void SetDestantion(string Destination1);
        void SetTrainNumber(int TrainNumber1);
        void SetTime(int hours; int minuts);

        string GetDestination();
        int GetTrainNumber();
        Time GetDepartureTime();

        friend ostream& operator<<(ostream& os, const TRAIN& train);
        friend istream& operator>>(istream& is, TRAIN& train);

    private:
        struct Time {
            int hours;
            int minutes;
            Time(int h = 0, int m = 0) : hours(h), minutes(m) {}
        };

        string Destination;
        int TrainNumber;
        Time DepartureTime;

};

#endif // TRAIN_H
