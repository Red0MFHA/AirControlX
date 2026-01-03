#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <cstring>
#include <unistd.h>    
#include<queue>
#include <chrono>
#include<semaphore.h>
#include <random>
#include <SFML/Graphics.hpp>
#include <pthread.h> 
using namespace std;
pthread_mutex_t currentacs_mutex = PTHREAD_MUTEX_INITIALIZER;
volatile bool running = true;
//output buffer
const int sizebuff = 1000;
char* buffer_out;
bool bufferHassValue=false;
const char* OutPipe= "Flight_Output";
pthread_mutex_t mutexOUT;
void output(char* buffer_out, int sizebuff) {
    pthread_mutex_lock(&mutexOUT);

    int fd = open(OutPipe, O_WRONLY);
    if (fd == -1) {
        perror("Failed to open pipe for writing");
        pthread_mutex_unlock(&mutexOUT);
        return;
    }

    // Only write the actual length of the string
    int len = strlen(buffer_out);
    if (len > 0) {
        write(fd, buffer_out, len);
    }

    close(fd);

    // Clear the buffer
    memset(buffer_out, 0, sizebuff);
    bufferHassValue = false;

    pthread_mutex_unlock(&mutexOUT);
}

// so first i will start by making the classes for the constant variables

// for typeofflight
enum class typeofac
{
	Commercial,
	Cargo,
    VIP,
	Emergency
};


//for typeofrunways

enum class typeofrunways {

	RunwayA,
	RunwayB,
	RunwayC

};

//for the phases of flight
enum class FlightPhase
{ Holding, 
Approach,
Landing,
Taxi,
Gate, 
TakeoffRoll,
Climb,
Cruise };

enum class flightdirection {
North,
South,
East,
West

};

enum FlightType {
International,
Domestic};

enum status {
Active,
Inactive};

// for my own concept
/*
 >aircrafts in airline
 >airline in airlineFactory
 >airlineFactory in FlightVR
 >FlightVR in main

*/
struct TimeForm{
    int Hour;
    int Min;
    int Sec;
};

inline std::ostream& operator<<(std::ostream& os, typeofac type) {
    switch (type) {
        case typeofac::Commercial: return os << "Commercial";
        case typeofac::Cargo: return os << "Cargo";
        case typeofac::VIP: return os << "VIP";
        case typeofac::Emergency: return os << "Emergency";
        default: return os << "Unknown";
    }
}


void getSpeedLimits(FlightPhase phase, int& minSpeed, int& maxSpeed, bool arrival) ;

class AVN {
    public:
        int challanid;
        string airlinename;
        string aircraftID;
        int flightnumber;
        typeofac aircraft;
        int recordedspeed;
        status st;
        bool paymentstatus;
        int daysremaining;
        int amount;
        
    AVN() {
        challanid = 0;
        airlinename = "";
        aircraftID = "";
        flightnumber = 0;
        aircraft = typeofac::Commercial;
        recordedspeed = 0;
        st = status::Inactive;
        paymentstatus = false;
        daysremaining = 0;
        amount = 0;
    }

    
        AVN(int id, string name, typeofac t, int speed)
            : challanid(id), airlinename(name), aircraft(t), recordedspeed(speed), st(status::Inactive) {
        }
    
    void display(){
    cout<<"Challan ID: "<<challanid<<endl;
    cout<<"air name: "<<airlinename<<endl;
    cout<<"Flight number: "<<aircraftID<<endl;
    cout<<"AMount: "<<amount<<endl;
    
    }
};



class Aircraft {
public:
    string ID;
    typeofac type;
    int flightNumber;
    string Airline;
    bool active; // checks if it carries flight
    int speed; // this speed is for the current phase 
    flightdirection fd;
    FlightPhase currentphase;
    int priority;
    TimeForm ScheduledTime;
    int i = 0;
    bool ArrivalT_DepartureF;
    unsigned int violation;
    int x;
    int y;
    int altitude;

   


    void speedset() {
        int a, b;
    static std::mt19937 rng(std::random_device{}()); // Thread-safe random engine

    if (this->fd == flightdirection::North || this->fd == flightdirection::South) {
        getSpeedLimits(this->currentphase, a, b, 1);
        if (a == 0) {
            a = 1;
        }
        int min = a - 1;
        int max = b + 1;
        std::uniform_int_distribution<int> dist(min, max);
        speed = dist(rng);
    } else {
        getSpeedLimits(this->currentphase, a, b, 0);
        if (a == 0) {
            a = 1;
        }
        int min = a - 1;
        int max = b + 1;
        std::uniform_int_distribution<int> dist(min, max);
        speed = dist(rng);
    }



}

    Aircraft() {
        ID = "AC" + to_string(i + 1);
        i++;
        currentphase = FlightPhase::Gate;
        active = false;
        fd = flightdirection::North;
    }
    Aircraft(string id, typeofac t, int s, FlightPhase p, flightdirection d) : ID(id), type(t), speed(s), currentphase(p), fd(d) { i++;active = false; }

    //active or not 
    bool isactive() {
        return active;
    }

    // direction set

    void setdirection(flightdirection f) {
        this->fd = f;

    }

    //phase set
    void setphase(FlightPhase fp) {
        this->currentphase = fp;
    }
    //to set the prority
    void setpriority() {

        if (type == typeofac::Emergency)
            priority = 3;
        else if (type == typeofac::VIP)
            priority = 2;
        else if (type == typeofac::Cargo)
            priority = 1;
        else
            priority = 0;


    }
    //violation 

    bool checkviolation() {
        int a, b;
        int prevviolation = violation;
        bool flag = 0;
        if (this->fd == flightdirection::North || this->fd == flightdirection::South) {

            //getSpeedLimits(this->currentphase, a, b, 1); //for arrivals

            //if (speed < a || speed>b)
            //    return false; // violating
            //else
            //    return true;

            if (this->currentphase == FlightPhase::Gate && speed > 10)
                violation++;
            else if (this->currentphase == FlightPhase::Taxi && speed > 30)
                violation++;
            else if (this->currentphase == FlightPhase::Landing && (speed > 240))
                violation++;
            else if (this->currentphase == FlightPhase::Approach && (speed < 240 || speed > 290))
                violation++;

            else if (this->currentphase == FlightPhase::Holding && speed > 600)
                violation++;

        }

        else {

            //getSpeedLimits(this->currentphase, a, b, 1); //for arrivals
            //if (speed < a || speed>b)
            //    return false; // violating
            //else
            //    return true;
            if (this->currentphase == FlightPhase::Gate && speed > 10)
                violation++;
            else if (this->currentphase == FlightPhase::Taxi && speed > 30)
                violation++;
            else if (this->currentphase == FlightPhase::TakeoffRoll && (speed > 290))
                violation++;
            else if (this->currentphase == FlightPhase::Climb && (speed > 463))
                violation++;

            else if (this->currentphase == FlightPhase::Cruise && (speed > 900 || speed < 800))
                violation++;

        }

        if (violation > prevviolation) {
            return true;
        }
        else
            return false;



    }
    //display


    
    };

vector <Aircraft*> currentacs;
class Airline {
    public:
        string name;
        typeofac type;
        int noofaircrafts;
        int activeflights;
        Aircraft* aircrafts;
        vector<AVN*> avn;
        vector<AVN*> historicalavn; //  this will get the paid avn 
        

    
        Airline() {
            name = '\0';
            type = typeofac::Commercial;
            noofaircrafts = 0;
            activeflights=0;
            string id = "\0";
            aircrafts=NULL;
            
          //  violation = new AVN(id,name, type, 0);
    
    
        }
    
        Airline(string n, typeofac type, int num, int a) {
        
            name = n;
            this->type = type;
            noofaircrafts = num;
            activeflights = a;
            aircrafts = new Aircraft[noofaircrafts];
            string id = "\0";
        
          
        }
    
       //display
    };


    class AirlineFactory {
public:
    Airline* airlines;
    int totalairlines;

    AirlineFactory() {
        totalairlines = 6;
        airlines = new Airline[totalairlines];
        airlines[0] = Airline("PIA", typeofac::Commercial, 6, 0);
        airlines[1] = Airline("AirBlue", typeofac::Commercial, 4, 0);
        airlines[2] = Airline("FedEx", typeofac::Cargo, 3, 0);
        airlines[3] = Airline("Pakistan Airforce", typeofac::Emergency, 2, 0);
        airlines[4] = Airline("Blue Dart", typeofac::Cargo, 2, 0);
        airlines[5] = Airline("AghaKhan Air", typeofac::Emergency, 2, 0);
    }
};



class Runway {
    public:
        typeofrunways runwayname;
        flightdirection *fd;
        bool isavailable;
        Aircraft* currentaircraft;
        sem_t sem;
        
    
        Runway() {
            runwayname = typeofrunways::RunwayC;
              fd = NULL;
              isavailable = 0;
              currentaircraft = nullptr;
              sem_init(&sem, 0, 1);
              
    
        }
        Runway(typeofrunways r, flightdirection * lol, bool b)
            :  runwayname(r), fd(lol), isavailable(b) , currentaircraft(nullptr) {sem_init(&sem, 0, 1);}
    
        //check runway using 
        typeofrunways getcurrentrunway() {
            return this->runwayname;
    
        }
    
       // bool isavailable() { return this->isavailable; }
        // what aircraft running
        void assignAircraft(Aircraft* aircraft) {
            if (aircraft != nullptr && isavailable) {
                currentaircraft = aircraft;
                isavailable = false;
    
            }
        }
    
        void clearAircraft() {
                currentaircraft = nullptr;
                isavailable = true; 
        }
    
        Aircraft* getCurrentAircraft() const {
                return currentaircraft;
        }
    };

class RunwayFactory {
public:
    Runway* runways;
    int totalrunways;

    RunwayFactory() {
        totalrunways = 3;
        runways = new Runway[totalrunways];
        flightdirection fd1[2] = { flightdirection::North,flightdirection::South };
        flightdirection fd2[2] = { flightdirection::East,flightdirection::West };
        
        runways[0] = Runway(typeofrunways::RunwayA, fd1, 1);
        runways[1] = Runway(typeofrunways::RunwayB, fd2, 1);
        runways[2] = Runway(typeofrunways::RunwayC,nullptr, 1);

    }
};




class FlightVR {
    public:
        struct AircraftComparator {
            bool operator()(const Aircraft* a, const Aircraft* b) const { // Priority order: Emergency > VIP > Cargo > Commercial 
                if(a==nullptr&&b==nullptr)
                    return false;
                else if(a==nullptr && b!=nullptr)
                    return true;
                else if(a!=nullptr && b==nullptr)
                    return false;

                if (a->priority != b->priority) {
                    return a->priority < b->priority; // higher priority = higher precedence
                }
                // Same priority: earlier queue entry time wins 
                int timeA = 0, timeB = 0;
                timeA = a->ScheduledTime.Sec + a->ScheduledTime.Min * 60 + a->ScheduledTime.Hour * 3600;
                timeB = b->ScheduledTime.Sec + b->ScheduledTime.Min * 60 + b->ScheduledTime.Hour * 3600;
                return timeA > timeB; // Later entry time = lower priority 
            } 
        };

        pthread_mutex_t mutex1;// For the arrival Queue
        pthread_mutex_t mutex2;// For the departure Queue
        //vector<Aircraft*> Flights_in_progress;
        priority_queue<Aircraft*, vector<Aircraft*>, AircraftComparator> Arrival;
        queue<pthread_t> ArrivvalThread;
        priority_queue<Aircraft*, vector<Aircraft*>, AircraftComparator> Departure;
        queue<pthread_t> DepartureThread;
        AirlineFactory* ARfactory;
        RunwayFactory* runwayfactory;
        FlightVR() {
            ARfactory = new AirlineFactory;
            runwayfactory = new RunwayFactory;
            pthread_mutex_init(&mutex1,NULL);
            pthread_mutex_init(&mutex2,NULL);
        }
        
        void InsertCraft(Aircraft* ar) {
        
            if (ar->ArrivalT_DepartureF) {
                pthread_mutex_lock(&mutex1);
                Arrival.push(ar);
                pthread_mutex_unlock(&mutex1);
            }
            else {
                pthread_mutex_lock(&mutex2);
                Departure.push(ar);
                pthread_mutex_unlock(&mutex2);
            }
        }


        //Functions to create threats to make the phase change
        friend void* FUNCPLANEarrival(void* arg);
        friend void* FUNCPLANEdeparture(void* arg);
       // static void* threadHelperA(void* context) {
        //    return ((FlightVR*)context)->FUNCPLANEarrival(context);
        //}
        //static void* threadHelperD(void* context) {
        //    return ((FlightVR*)context)->FUNCPLANEdeparture(context);
        //}
        
        

        int UpdateRunwayA(Aircraft*ar) {
            //to see if at top is current aircreaft
            while (Arrival.top()!=ar);
            pthread_mutex_lock(&mutex1);// mutexx so no other thread inttervenes in this Runway allocation
            Arrival.pop();
            if (ar->type == typeofac::Commercial || ar->type == typeofac::VIP)
                ArrivvalThread.push(pthread_self());
            pthread_mutex_unlock(&mutex1);
            // to see if emergency or not
            if (ar->type == typeofac::Emergency || ar->type == typeofac::Cargo) {
                sem_wait(&(runwayfactory->runways[2].sem));
                runwayfactory->runways[2].assignAircraft(ar);
                //Arrival.pop();
               // pthread_mutex_unlock(&mutex1);
                return 2;
            }
            else if (Arrival.size() > 10) { // for overflow
                sem_wait(&(runwayfactory->runways[2].sem)); 
                while (!(ArrivvalThread.front() == pthread_self() && runwayfactory->runways[2].isavailable));
                ArrivvalThread.pop();
                runwayfactory->runways[2].assignAircraft(ar);
                //Arrival.pop();
                //pthread_mutex_unlock(&mutex1);
                return 2;
            }
            else {//for normal arreivals
                sem_wait(&(runwayfactory->runways[0].sem));
                while (!(ArrivvalThread.front() == pthread_self() && runwayfactory->runways[0].isavailable));
                ArrivvalThread.pop();
                runwayfactory->runways[0].assignAircraft(ar);
                //Arrival.pop();
                //pthread_mutex_unlock(&mutex1);
                return 0;
            }
        }

      /*  int UpdateRunwayD(Aircraft* ar) {
            //to see if at top is current aircreaft
           
            
            
            while (Departure.top() != ar);
            pthread_mutex_lock(&mutex2);// mutexx so no other thread inttervenes in this Runway allocation
            Departure.pop();
            if (ar->type == typeofac::Commercial || ar->type == typeofac::VIP)
                DepartureThread.push(pthread_self());
            pthread_mutex_unlock(&mutex2);
            // to see if emergency or not
            if (ar->type == typeofac::Emergency || ar->type == typeofac::Cargo) {
                sem_wait(&(runwayfactory->runways[2].sem));
                runwayfactory->runways[2].assignAircraft(ar);
                //Arrival.pop();
               // pthread_mutex_unlock(&mutex1);
                return 2;
            }
            else if(Departure.size() > 10) { // for overflow
                sem_wait(&(runwayfactory->runways[2].sem));
                while (!(DepartureThread.front() == pthread_self() && runwayfactory->runways[2].isavailable));
                DepartureThread.pop();
                runwayfactory->runways[2].assignAircraft(ar);
                //Arrival.pop();
                //pthread_mutex_unlock(&mutex1);
                return 2;
            }
            else {//for normal arreivals
                sem_wait(&(runwayfactory->runways[0].sem));
                while (!(DepartureThread.front() == pthread_self() && runwayfactory->runways[1].isavailable));
                DepartureThread.pop();
                runwayfactory->runways[1].assignAircraft(ar);
                //Arrival.pop();
                //pthread_mutex_unlock(&mutex1);
                return 1;
            }
        }
*/
int UpdateRunwayD(Aircraft* ar) {
    auto start = std::chrono::steady_clock::now();
    while (Departure.top() != ar) {
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::steady_clock::now() - start).count();
        if (elapsed > 30) { // Timeout after 30 seconds
            std::cerr << "Timeout waiting for aircraft " << ar->ID
                      << " to reach top of Departure queue" << std::endl;
            return -1; // Indicate failure
        }
        usleep(100000); // Sleep 100ms to avoid CPU thrashing
    }
    pthread_mutex_lock(&mutex2);
    Departure.pop();
    if (ar->type == typeofac::Commercial || ar->type == typeofac::VIP)
        DepartureThread.push(pthread_self());
    pthread_mutex_unlock(&mutex2);
    if (ar->type == typeofac::Emergency || ar->type == typeofac::Cargo) {
        sem_wait(&(runwayfactory->runways[2].sem));
        runwayfactory->runways[2].assignAircraft(ar);
        return 2;
    } else if (Departure.size() > 10) {
        sem_wait(&(runwayfactory->runways[2].sem));
        while (!(DepartureThread.front() == pthread_self() && runwayfactory->runways[2].isavailable));
        DepartureThread.pop();
        runwayfactory->runways[2].assignAircraft(ar);
        return 2;
    } else {
        sem_wait(&(runwayfactory->runways[1].sem)); // Fix: Use runways[1].sem
        while (!(DepartureThread.front() == pthread_self() && runwayfactory->runways[1].isavailable));
        DepartureThread.pop();
        runwayfactory->runways[1].assignAircraft(ar);
        return 1;
    }
}

} Simulator;


void* FUNCPLANEarrival(void* arg) {
    Aircraft* ar = (Aircraft*)arg;
    auto start = chrono::high_resolution_clock::now(); // Start time
    chrono::high_resolution_clock::time_point end ;   
    if (ar->currentphase == FlightPhase::Holding) {
        sleep(10);
        Simulator.InsertCraft(ar);
        string msg;
        strcat(buffer_out, "\nFlight inserted at Holding Successfully::  " + *(ar->ID).c_str());
        bufferHassValue=true;
        int AllocatedRunway=-1;
        AllocatedRunway = Simulator.UpdateRunwayA(ar);
        end = chrono::high_resolution_clock::now();
        string ktr = "";
        ktr = (AllocatedRunway == 2) ? "C" : (AllocatedRunway == 1) ? "B" : (AllocatedRunway == 0) ? "A" : "N/A";
        msg = "\nAllocated Runway " + ktr + " Successfully to flight  " + *(ar->ID).c_str() + "\n";
        strcpy(buffer_out, msg.c_str());
        bufferHassValue=true;
        output(buffer_out,sizebuff);
        sleep(10);
        ar->currentphase = FlightPhase::Approach;
        strcpy(buffer_out, "\nFlight is approaching Successfully::  " + *(ar->ID).c_str());
        bufferHassValue=true;
        output(buffer_out,sizebuff);
        sleep(10);
        ar->currentphase = FlightPhase::Landing;
        strcpy(buffer_out, "\nFlight is landing Successfully::  " + *(ar->ID).c_str());
        bufferHassValue=true;
        output(buffer_out,sizebuff);
        sleep(10);
        ar->currentphase = FlightPhase::Taxi;
        strcpy(buffer_out, "\nFlight is taxiing Successfully::  " + *(ar->ID).c_str());
        bufferHassValue=true;
        output(buffer_out,sizebuff);
        sleep(2);
        Simulator.runwayfactory->runways[AllocatedRunway].clearAircraft();
        sem_post(&(Simulator.runwayfactory->runways[AllocatedRunway].sem));
        msg = "\nCleared Runway " + ktr+ " Successfully by flight  " + *(ar->ID).c_str() + "\n";
        strcpy(buffer_out,msg.c_str() );
        bufferHassValue=true;
        output(buffer_out,sizebuff);
    }
    else if (ar->currentphase == FlightPhase::Approach) {
        Simulator.InsertCraft(ar);
        strcpy(buffer_out, "\nFlight is approaching Successfully::  " + *(ar->ID).c_str());
        bufferHassValue=true;
        output(buffer_out,sizebuff);
        int AllocatedRunway = -1;
        AllocatedRunway = Simulator.UpdateRunwayA(ar);
        end = chrono::high_resolution_clock::now();
        
        string ktr = "",msg;
        ktr = (AllocatedRunway == 2) ? "C" : (AllocatedRunway == 1) ? "B" : (AllocatedRunway == 0) ? "A" : "N/A";
        msg = "\nAllocated Runway " + ktr + " Successfully to flight  " + *(ar->ID).c_str() + "\n";
        strcpy(buffer_out, msg.c_str());
        bufferHassValue=true;
        output(buffer_out,sizebuff);
        sleep(10);
        ar->currentphase = FlightPhase::Landing;
        
        strcpy(buffer_out, "\nFlight is landing Successfully::  " + *(ar->ID).c_str());
        bufferHassValue=true;
        output(buffer_out,sizebuff);
        sleep(10);
        ar->currentphase = FlightPhase::Taxi;
        strcpy(buffer_out, "\nFlight is taxiing Successfully::  " + *(ar->ID).c_str());
        bufferHassValue=true;
        output(buffer_out,sizebuff);
        sleep(5);
        Simulator.runwayfactory->runways[AllocatedRunway].clearAircraft();
        sem_post(&(Simulator.runwayfactory->runways[AllocatedRunway].sem));
        msg = "\nCleared Runway " + ktr + " Successfully by flight  " + (ar->ID).c_str() + "\n";
        strcpy(buffer_out, msg.c_str());
        bufferHassValue=true;
        output(buffer_out,sizebuff);
    }
    chrono::duration<double, std::milli> waitTime = end - start;
    string msg = "Flight request Completed Successfully::  \t" + (ar->ID) + " with waitTime " + to_string(waitTime.count()) + " ms\n";
    strcpy(buffer_out,msg.c_str());
    bufferHassValue=true;
    output(buffer_out,sizebuff);
    ar->active=false;
	pthread_mutex_lock(&currentacs_mutex);
for (int i = currentacs.size() - 1; i >= 0; i--) {
    if (!currentacs[i]->active)
        currentacs.erase(currentacs.begin() + i);
}
pthread_mutex_unlock(&currentacs_mutex);
    pthread_exit(nullptr);
}

void* FUNCPLANEdeparture(void* arg) {
    Aircraft* ar = (Aircraft*)arg;
    
    auto start = chrono::high_resolution_clock::now(); // Start time
    chrono::high_resolution_clock::time_point end;
    if (ar->currentphase == FlightPhase::Gate) {
    
    strcpy(buffer_out, "\nFlight inserted at gate Successfully::  " + *(ar->ID).c_str());
    bufferHassValue=true;
    output(buffer_out, sizebuff);
    memset(buffer_out, 0, sizebuff);  // Clear buffer
    
    Simulator.InsertCraft(ar);
    int AllocatedRunway = -1;
    AllocatedRunway = Simulator.UpdateRunwayD(ar);

    end = chrono::high_resolution_clock::now();
    string ktr="", msg;
    ktr = (AllocatedRunway == 2) ? "C" : (AllocatedRunway == 1) ? "B" : (AllocatedRunway == 0) ? "A" : "N/A";

    msg = "\nAllocated Runway " + ktr + " Successfully to flight  " + *(ar->ID).c_str() + "\n";
    strcpy(buffer_out, msg.c_str());
    bufferHassValue=true;
    output(buffer_out, sizebuff);
    memset(buffer_out, 0, sizebuff);  // Clear buffer
    sleep(9);
    ar->currentphase = FlightPhase::Taxi;
    
    strcpy(buffer_out, "\nFlight going to Taxi Successfully::  " + *(ar->ID).c_str());
    bufferHassValue=true;
    output(buffer_out, sizebuff);
    memset(buffer_out, 0, sizebuff);  // Clear buffer
    sleep(7);
    ar->currentphase = FlightPhase::TakeoffRoll;
    strcpy(buffer_out, "\nFlight going to Takeoff Successfully::  " + *(ar->ID).c_str());
    bufferHassValue=true;
    output(buffer_out, sizebuff);
    memset(buffer_out, 0, sizebuff);  // Clear buffer
    sleep(7);
    ar->currentphase = FlightPhase::Climb;
    strcpy(buffer_out, "\nFlight climbing now::  " + *(ar->ID).c_str());
    bufferHassValue=true;
    output(buffer_out, sizebuff);
    memset(buffer_out, 0, sizebuff);  // Clear buffer
    sleep(2);
    Simulator.runwayfactory->runways[AllocatedRunway].clearAircraft();
    msg = "\nCleared Runway " + ktr + " Successfully by flight  " + *(ar->ID).c_str() + "\n";
    strcpy(buffer_out, msg.c_str());
    bufferHassValue=true;
    output(buffer_out, sizebuff);
    memset(buffer_out, 0, sizebuff);  // Clear buffer
    
    sem_post(&(Simulator.runwayfactory->runways[AllocatedRunway].sem));
}

    
    else if (ar->currentphase == FlightPhase::Taxi) {
        Simulator.InsertCraft(ar);
        strcpy(buffer_out, "\nFlight going to Taxi Successfully::  " + *(ar->ID).c_str());
        bufferHassValue=true;
        output(buffer_out,sizebuff);
        int AllocatedRunway = -1;
        AllocatedRunway = Simulator.UpdateRunwayD(ar);
        end = chrono::high_resolution_clock::now();
        
        string ktr = "",msg;
        ktr = (AllocatedRunway == 2) ? "C" : (AllocatedRunway == 1) ? "B" : (AllocatedRunway == 0) ? "A" : "N/A";

        msg = "\nAllocated Runway " + ktr + " Successfully to flight  " + *(ar->ID).c_str() + "\n";
        strcpy(buffer_out, msg.c_str());
        bufferHassValue=true;
        output(buffer_out,sizebuff);
        sleep(9);
        ar->currentphase = FlightPhase::TakeoffRoll;
        
        strcpy(buffer_out, "\nFlight going to Takeoff Successfully::  " + *(ar->ID).c_str());
        bufferHassValue=true;
        output(buffer_out,sizebuff);
        //sleep(4);
        sleep(7);
        ar->currentphase = FlightPhase::Climb;
        
       // cout<<"i am climbing"<<endl;
        strcpy(buffer_out, "\nFlight climbing now::  " + *(ar->ID).c_str());
        bufferHassValue=true;
        output(buffer_out,sizebuff);
        sleep(5);
        Simulator.runwayfactory->runways[AllocatedRunway].clearAircraft();
        msg = "\nCleared Runway " + ktr + " Successfully by flight  " + *(ar->ID).c_str() + "\n";
        strcpy(buffer_out, msg.c_str());
        bufferHassValue=true;
        output(buffer_out,sizebuff);
        sem_post(&(Simulator.runwayfactory->runways[AllocatedRunway].sem));
    }
    chrono::duration<double, std::milli> waitTime = end - start;
    string msg = "Flight request Completed Successfully::  \t" + (ar->ID) + " with waitTime " + to_string(waitTime.count()) + " ms\n";

    strcpy(buffer_out, msg.c_str());
    bufferHassValue=true;
    output(buffer_out,sizebuff);
    ar->active=false;
    pthread_mutex_lock(&currentacs_mutex);
for (int i = currentacs.size() - 1; i >= 0; i--) {
    if (!currentacs[i]->active)
        currentacs.erase(currentacs.begin() + i);
}
pthread_mutex_unlock(&currentacs_mutex);
    pthread_exit(nullptr);
}





//class Flight {
//
//	string flightnumber;
//	Aircraft aircraft;
//	int time;
//	int priority;
//	status st;
//	flightdirection direction;
//	FlightType type; // even though can be determined by direction but gives better readability
//
//  
//
//
//	Flight(string n, Aircraft ac, int t, int p, status s, flightdirection fd, FlightType ft) : flightnumber(n),
//		aircraft(ac), time(t), priority(p), st(s), direction(fd), type(ft) {}
//
//
//};





void getSpeedLimits(FlightPhase phase, int& minSpeed, int& maxSpeed, bool arrival) {
    if (arrival) {
        switch (phase) {
        case FlightPhase::Holding:
            minSpeed = 400; maxSpeed = 600;

            break;
        case FlightPhase::Approach:
            minSpeed = 240; maxSpeed = 290;

            break;
        case FlightPhase::Landing:
            minSpeed = 30; maxSpeed = 240;

            break;
        case FlightPhase::Taxi:
            minSpeed = 15; maxSpeed = 30;

            break;
        case FlightPhase::Gate:
            minSpeed = 0; maxSpeed = 5;

            break;
        default:
            minSpeed = 0; maxSpeed = 0;

        }
    }
    else {
        switch (phase) {
        case FlightPhase::Gate:
            minSpeed = 0; maxSpeed = 5;

            break;
        case FlightPhase::Taxi:
            minSpeed = 15; maxSpeed = 30;

            break;
        case FlightPhase::TakeoffRoll:
            minSpeed = 0; maxSpeed = 290;

            break;
        case FlightPhase::Climb:
            minSpeed = 250; maxSpeed = 463;

            break;
        case FlightPhase::Cruise:
            minSpeed = 800; maxSpeed = 900;

            break;
        default:
            minSpeed = 0; maxSpeed = 0;

        }
    }
}










void moveRunwayA(Aircraft* ar){
    if(ar==nullptr){
        return;
    }
    if(ar->x==0 && ar->y==0){
        ar->x=200;
        ar->y=50;
    }
    else if(ar->currentphase == FlightPhase::Approach){
        if(ar->y<100)
            ar->y +=1;
    }
    else if(ar->currentphase == FlightPhase::Landing){
        if(ar->y<370)
            ar->y +=2;
    }
    else if(ar->currentphase == FlightPhase::Taxi){
        if(ar->y==450 && ar->x>150)
            ar->x -=2;
        if(ar->y<450)
            ar->y +=2;
    }
}


void moveRunwayB(Aircraft* ar){
    if(ar==nullptr){
        return;
    }
    if(ar->x==0 && ar->y==0){
        ar->x=150;
        ar->y=420;
    }
    else if(ar->currentphase == FlightPhase::Gate){
        ar->x=150;
        ar->y=420;
    }
    else if(ar->currentphase == FlightPhase::Taxi){
        if(ar->x<300)
            ar->x+=1;
    }
    else if(ar->currentphase == FlightPhase::TakeoffRoll){
        if(ar->x<450)
            ar->x+=2;
        else {
            ar->x+=3;
            ar->y-=1;
        }
            
    }
}

void moveRunwayCdept(Aircraft* ar){
    if(ar==nullptr){
        return;
    }
    if(ar->x==0 && ar->y==0){
        ar->x=150;
        ar->y=360;
    }
    else if(ar->currentphase == FlightPhase::Gate){
        ar->x=150;
        ar->y=360;
    }
    else if(ar->currentphase == FlightPhase::Taxi){
        if(ar->x<300)
            ar->x+=1;
    }
    else if(ar->currentphase == FlightPhase::TakeoffRoll){
        if(ar->x<450)
            ar->x+=2;
        else {
            ar->x+=3;
            ar->y-=1;
        }
            
    }
}

void moveRunwayCarrivl(Aircraft* ar){
    if(ar==nullptr){
        return;
    }
    if(ar->x==0 && ar->y==0){
        ar->x=550;
        ar->y=400;
    }
    else if(ar->currentphase == FlightPhase::Approach){
        if(ar->x>500)
            ar->x -=1;
    }
    else if(ar->currentphase == FlightPhase::Landing){
        if(ar->x>220)
            ar->x -=2;
    }
    else if(ar->currentphase == FlightPhase::Taxi){

        if(ar->x>50)
            ar->x -=2;
    }
}
void* RunwaySFML(void*){
    sf::RenderWindow window(sf::VideoMode(600, 500), "SFML Airplane Radar Window");
    sf::Font font;
    //window.setVerticalSyncEnabled(false);
    sf::Texture planeTexture;
    planeTexture.loadFromFile("/home/Fawad2006/Desktop/LABS_OS/Project/private.png");
    
    sf::Sprite planeSprite[4];
    //0 = runway a land
    planeSprite[0].setTexture(planeTexture);
    planeSprite[0].setPosition(100, 100);
    planeSprite[0].setScale(0.2,0.2);
    planeSprite[0].rotate(180.f);
    //1 = runway B dept
    planeSprite[1].setTexture(planeTexture);
    planeSprite[1].setPosition(100, 100);
    planeSprite[1].setScale(0.2,0.2);
    planeSprite[1].rotate(90.f);
    //2= runway c arrival
    planeSprite[2].setTexture(planeTexture);
    planeSprite[2].setPosition(100, 100);
    planeSprite[2].setScale(0.2,0.2);
    planeSprite[2].rotate(270.f);
    //4= runway c depart
    planeSprite[3].setTexture(planeTexture);
    planeSprite[3].setPosition(100, 100);
    planeSprite[3].setScale(0.2,0.2);
    planeSprite[3].rotate(90.f);
    //background sprite
    
    sf::Texture backTexture;
    backTexture.loadFromFile("/home/Fawad2006/Desktop/LABS_OS/Project/background.jpeg");
    sf::Sprite backSprite(backTexture);
    backSprite.setPosition(0, 0);
    backSprite.setScale(1.9,3.2);

    //sprites for runway
    sf::Texture runwayTexture;
    runwayTexture.loadFromFile("/home/Fawad2006/Desktop/LABS_OS/Project/runway1.PNG");
    sf::Sprite runwayASprite(runwayTexture);
    runwayASprite.setPosition(150, 100);
    runwayASprite.setScale(0.8,1.1);

    sf::Sprite runwayBSprite(runwayTexture);
    runwayBSprite.setPosition(500, 420);
    runwayBSprite.setScale(0.8,1.1);
    runwayBSprite.rotate(90.f);
    sf::Sprite runwayCSprite(runwayTexture);
    runwayCSprite.setPosition(500, 350);
    runwayCSprite.setScale(0.8,1.1);
    runwayCSprite.rotate(90.f);

    //taxi area
    sf::Texture TaxiTexture;
    TaxiTexture.loadFromFile("/home/Fawad2006/Desktop/LABS_OS/Project/taxi.jpeg");
    sf::Sprite TaxiSprite(TaxiTexture);
    TaxiSprite.setPosition(100, 345);
    TaxiSprite.setScale(0.12,0.12);
    TaxiSprite.setColor(sf::Color(255,255,255,128));

    //gates
    sf::Texture GateTexture;
    GateTexture.loadFromFile("/home/Fawad2006/Desktop/LABS_OS/Project/hangar.png");
    sf::Sprite GateSprite(GateTexture);
    GateSprite.setPosition(50, 345);
    GateSprite.setScale(0.3,0.4);
    sf::Sprite Gate1Sprite(GateTexture);
    Gate1Sprite.setPosition(50, 415);
    Gate1Sprite.setScale(0.3,0.4);
    sf::Clock frameClock;    
    while (window.isOpen() && running)
    {
        if (frameClock.getElapsedTime().asMilliseconds() < 16) 
            continue;

        frameClock.restart();
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            window.close();
        }
        
        window.clear(sf::Color::White);
        window.draw(backSprite);
        //window.draw(planeSprite);
        window.draw(TaxiSprite);
        window.draw(GateSprite);
        window.draw(Gate1Sprite);
        window.draw(runwayASprite);
        window.draw(runwayBSprite);
        window.draw(runwayCSprite);
        //to movve and draw planes
        for(int i=0;i<3;i++){
            if(Simulator.runwayfactory->runways[i].currentaircraft!=nullptr){
                if(i==0){//for runway A
                    moveRunwayA(Simulator.runwayfactory->runways[i].currentaircraft);
                    planeSprite[0].setPosition(Simulator.runwayfactory->runways[i].currentaircraft->x,Simulator.runwayfactory->runways[i].currentaircraft->y);
                    window.draw(planeSprite[0]);
                }
                if(i==1){//for runway B
                    moveRunwayB(Simulator.runwayfactory->runways[i].currentaircraft);
                    /*
                    if(Simulator.runwayfactory->runways[i].currentaircraft->x>450){
                    sf::Vector2f scale = planeSprite[1].getScale();
                    float X = scale.x+0.005;
                    float Y= scale.y+0.005;
                    planeSprite[1].setScale(X,Y);
                    }*/

                    planeSprite[1].setPosition(Simulator.runwayfactory->runways[i].currentaircraft->x,Simulator.runwayfactory->runways[i].currentaircraft->y);
                    window.draw(planeSprite[1]);
                }
                if(i==2){
                    if(Simulator.runwayfactory->runways[i].currentaircraft->ArrivalT_DepartureF){
                        moveRunwayCarrivl(Simulator.runwayfactory->runways[i].currentaircraft);
                        planeSprite[2].setPosition(Simulator.runwayfactory->runways[i].currentaircraft->x,Simulator.runwayfactory->runways[i].currentaircraft->y);
                        window.draw(planeSprite[2]);
                    }
                    else {
                        moveRunwayCdept(Simulator.runwayfactory->runways[i].currentaircraft);
                        planeSprite[3].setPosition(Simulator.runwayfactory->runways[i].currentaircraft->x,Simulator.runwayfactory->runways[i].currentaircraft->y);
                        window.draw(planeSprite[3]);
                    }
                    
                }
            }
            else{
                //planeSprite[i].setScale(0.2,0.2);
                //planeSprite[i].setPosition(0,0);
            }
        }
        
        
        //window.draw(inputText);
        window.display();
    }
    pthread_exit(nullptr);
}

