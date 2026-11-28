#include "PQType.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <vector>
#include <string>
#include <cctype>
using namespace std;

class Customer
{
public:
    string fullname;
    int arrivalNumber;
    int arrivalTime;
    int priority;
    int waitingTime;

    Customer()
    {
        fullname = "";
        arrivalNumber = 0;
        arrivalTime = 0;
        priority = 0;
        waitingTime = 0;
    }

    Customer(string name, int num, int time)
        : fullname(name), arrivalNumber(num), arrivalTime(time), priority(0), waitingTime(0)
    {
        priority = static_cast<int>(name.length());
    }

    bool operator<(const Customer &other) const
    {
        if (priority != other.priority)
            return priority < other.priority;
        return arrivalNumber > other.arrivalNumber;
    }
};

string Trim(const string &text)
{
    size_t first = 0;
    size_t last = text.length();

    while (first < last &&
           isspace(static_cast<unsigned char>(text[first])))
        first++;
    while (last > first &&
           isspace(static_cast<unsigned char>(text[last - 1])))
        last--;

    return text.substr(first, last - first);
}

int main()
{
    srand(static_cast<unsigned>(time(NULL)));

    const int MAX_NAMES = 31;
    int nameCount = 0;
    string name[MAX_NAMES];

    ifstream roster("roster.txt");
    if (!roster)
    {
        cerr << "Could not open roster.txt" << endl;
        exit(1);
    }

    string line;
    while (nameCount < MAX_NAMES && getline(roster, line))
    {
        line = Trim(line);
        if (!line.empty())
        {
            name[nameCount++] = line;
        }
    }
    roster.close();

    if (nameCount == 0)
    {
        cerr << "No names were read from roster.txt" << endl;
        exit(1);
    }

    int MAX_SERVED = 200;
    PQType<Customer> customersPQ(MAX_SERVED);
    int servedCount = 0;
    int arrivalTracker = 0;
    int timer = 0;
    vector<Customer> servedCustomers;
    servedCustomers.reserve(MAX_SERVED);

    // The first ten customers arrive before the store opens.
    for (int i = 0; i < 10; i++)
    {
        arrivalTracker++;
        customersPQ.Enqueue(Customer(name[rand() % nameCount],
                                     arrivalTracker, 0));
    }

    // After opening, approximately 60% of each time step produces an arrival
    // and approximately 40% produces a service.
    while (servedCount < MAX_SERVED)
    {
        timer++;

        if ((rand() % 100) < 60)
        {
            arrivalTracker++;
            customersPQ.Enqueue(Customer(name[rand() % nameCount],
                                         arrivalTracker, timer));
        }

        if ((rand() % 100) < 40 && !customersPQ.IsEmpty())
        {
            Customer served;
            customersPQ.Dequeue(served);
            served.waitingTime = timer - served.arrivalTime;
            servedCustomers.push_back(served);
            servedCount++;
        }
    }

    ofstream waitTimes("ld_wait_times.txt");
    if (!waitTimes)
    {
        cerr << "Could not create ld_wait_times.txt" << endl;
        exit(1);
    }

    sort(servedCustomers.begin(), servedCustomers.end(),
         [](const Customer &first, const Customer &second)
         {
             if (first.waitingTime != second.waitingTime)
                 return first.waitingTime < second.waitingTime;
             return first.arrivalNumber < second.arrivalNumber;
         });

    waitTimes << "Name,Wait Time\n";
    cout << "Customers served: " << servedCount << "\n";
    cout << "Simulation time: " << timer << "\n\n";
    cout << "Wait times from fastest to slowest:\n";

    for (const Customer &customer : servedCustomers)
    {
        waitTimes << customer.fullname << "," << customer.waitingTime << "\n";
        cout << customer.fullname << " - " << customer.waitingTime << "\n";
    }

    waitTimes.close();
    return 0;
}