#include<iostream>
#include<unistd.h>
#include <sys/stat.h>  // mkfifo
#include <fcntl.h>     // O_* constants
#include <sys/wait.h>  // wait
#include <sys/types.h> 
#include <mutex>
//#include<Module1>
#include "/home/Fawad2006/Desktop/LABS_OS/Project/basitModule1.h"


int totalviolations = 0;
// this function will keep checking for violations for all flights that are currently active

void* atcsControllerMonitor(void* arg) {

    while (true) {
    	
 for (int i=0 ; i< currentacs.size() ; i++){
 pthread_mutex_lock(&currentacs_mutex);
Aircraft * ac = currentacs[i];
pthread_mutex_unlock(&currentacs_mutex);
		
			ac->speedset(); // this will set a new speed
			//std::cout << "Generated speed: " << ac->speed<<" for aircraft "<<currentacs << std::endl;
			//cout<<"Current speed of aircraft"<<i<<" is: "<<ac->speed<<endl;
			/* switch(ac->currentphase) {
        case FlightPhase::Climb:
            cout << "Phase of aircraft is: climb" << endl;
            break;
          case FlightPhase::Cruise:
           cout << "Phase of aircraft is: CRUISE" << endl;
            break;
        case FlightPhase::TakeoffRoll:
            cout << "Phase of aircraft is: takeofroll" << endl;
            break;
        case FlightPhase::Gate:
            cout << "Phase of aircraft is: Gate" << endl;
            break;
        case FlightPhase::Taxi:
            cout << "Phase of aircraft is: Taxi" << endl;
            break;
        default:
            cout << "Phase of aircraft is: Unknown" << endl;
    }*/

                   if (ac->checkviolation()) {
                 //  cout<<"Aircraft is violated at speed: "<<ac->speed<<endl;
                   // now check for violation
                        // we will create AVN object
                       AVN* newviolation = new AVN();
                       newviolation->aircraft = ac->type;
                       newviolation->aircraftID = ac->ID;
                       newviolation->airlinename = ac->Airline;
                       newviolation->challanid = totalviolations; // if violation is sixth till yet then id is 6
                       newviolation->flightnumber = ac->flightNumber;
                       newviolation->recordedspeed = ac->speed;
                       newviolation->daysremaining = 3;
                       newviolation->paymentstatus = 0;
			            newviolation->amount=0;
			            totalviolations++;
                       int fineamount = 0;
                       if (ac->type == typeofac::Commercial) {
                           fineamount += 500000;
                           fineamount += ( fineamount * 15) / 100;
                           newviolation->amount += fineamount;
                       }
                       else if (ac->type == typeofac::Cargo) {
                           fineamount += 700000;
                           fineamount += (fineamount * 15) / 100;
                           newviolation->amount += fineamount;
                       }
                       // now push into avn vector 
                      
			for (int i=0 ; i< 6 ; i++){
			if (newviolation->airlinename == Simulator.ARfactory->airlines[i].name){
				Simulator.ARfactory->airlines[i].avn.push_back(newviolation);
			 cout<<"AVN ka size: "<<Simulator.ARfactory->airlines[i].avn.size();
			//newviolation->display();
				//cout<<"Violation is pushed to airlines avn array for airline: "<< Simulator.ARfactory->airlines[i].name<<endl;
				}
			}

                       // now this information need to be forwarded to airline portal and stripepay which will be implemented further


                   }


                        }
                       sleep(1); // Delay to simulate real-time checking
    
                    }
                  
                
    return nullptr;
}



/*
int input(char* buffer_out){
    int i=1;
    cout << "Welcome to Airport Simulation!" <<endl;
    cout<<"Menu:\n0.Exit\n1.Input\n2.Display Buffer States\n3.Show and Pay Violations\nValue: ";
    cin>>i;
    if(i==0){
        bufferHassValue=true;
        buffer_out[0]='e' ; buffer_out[1]='x' ; buffer_out[2]='i' ; buffer_out[3]='t'; buffer_out[4]='\0';
        return 0;
    }
    else if(i==1){
        //strcpy(buffer_out,"Holo\n");
        int n;
        cout<<"Input Flight Number!";
        string fn;
        cin>>fn;
        typeofac tp;
        cout<<"Airplane Type\n1.Commercial\n2.Cargo\n3.VIP\n4.Emergency\nchoice:";
        cin>>n;
        switch (n){
            case 1:
                
                tp=typeofac::Commercial;

                break;
            case 2:
                tp=typeofac::Cargo;
                
                break;
            case 3:
                
                tp=typeofac::VIP;
                break;
            case 4:
                tp=typeofac::Emergency;
                break;
            default:
                tp=typeofac::Commercial;
                break;
        }
        string ar;
        if(tp==typeofac::Cargo){
            cout<<"Airline:\n1.Fed Ex\n2.Blue Dart\n choice:";
            cin>>n;
            switch (n){
                case 1:
                ar="FedEx";
                break;
                case 2:
                ar="Blue Dart";
                break;
            }
        }
        else if(tp==typeofac::Commercial){
            cout<<"Airline:\n1.PIA\n2.AirBlue\n choice:";
            cin>>n;
            switch (n){
                case 1:
                ar="PIA";
                break;
                case 2:
                ar="AirBlue";
                break;
            }
        }
        else if(tp==typeofac::Emergency){
            cout<<"Airline:\n1.Pakistan Airforce\n2.AghaKhan Air\n choice:";
            cin>>n;
            switch (n){
                case 1:
                ar="Pakistan Airforce";
                break;
                case 2:
                ar="AghaKhan Air";
                break;
            }
        }
        
        bool arrival=0,landing=0;
        cout<<"State 1. Arrival 2. Departure \nChoice: ";
        cin>>n;
        string st;
        switch (n){
            case 1:
            st="Arrival";
            arrival = 1;
            break;
            case 2:
            st="Departure";
            landing = 1;
            break;
        }
        FlightPhase ph;
        flightdirection fd;
        if(st=="Arrival"){
            cout<<"Enter Phase:\n1.Holding\n2.Approach\nchoice: ";
            cin>>n;
            switch (n){
                case 1:
                ph= FlightPhase::Holding;
                break;
                case 2:
                ph= FlightPhase::Approach;
                break;
            }
            fd=flightdirection::South;
        }
        else if(st=="Departure"){
            cout<<"Enter Phase:\n1.Gate\n2.Taxi\nchoice: ";
            cin>>n;
            switch (n){
                case 1:
                ph= FlightPhase::Gate;
                break;
                case 2:
                ph= FlightPhase::Taxi;
                break;
            }
            fd=flightdirection::West;
        }
        TimeForm tt;
        cout<<"Enter ScheduledTime [hh ]: ";
        cin>>tt.Hour;
        cout<<"Enter ScheduledTime mm ]: ";
        cin>>tt.Min;
        cout<<"Enter ScheduledTime [ ss]: ";
        cin>>tt.Sec;
        //Flight Data Input Complete
 //Transfereing to buffer
     
        //Now Finding the airline linking pointer to the entry aircraft
       
        int ii;
        // first check the airline
        for (ii = 0; ii < 6; ii++) {
            if (Simulator.ARfactory->airlines[ii].name == ar)
                break;

        }
        // now we have the airline index we will go  in that airline and check for aircraft availability
        bool Allocated = false;
        Aircraft* ars;
        for (int j = 0; j < Simulator.ARfactory->airlines[ii].noofaircrafts; j++) {
            if (!Simulator.ARfactory->airlines[ii].aircrafts[j].isactive()) {

                // indicates that the nearest possible index is free , so lets make it active and set the values
                Simulator.ARfactory->airlines[ii].aircrafts[j].active = true;
                Simulator.ARfactory->airlines[ii].aircrafts[j].ID = fn;
                Simulator.ARfactory->airlines[ii].aircrafts[j].type = tp;
                Simulator.ARfactory->airlines[ii].aircrafts[j].currentphase = ph;
                Simulator.ARfactory->airlines[ii].aircrafts[j].fd = fd;
                Simulator.ARfactory->airlines[ii].aircrafts[j].Airline = ar;

                Simulator.ARfactory->airlines[ii].aircrafts[j].setpriority();
                Simulator.ARfactory->airlines[ii].aircrafts[j].ScheduledTime.Hour = tt.Hour;
                Simulator.ARfactory->airlines[ii].aircrafts[j].ScheduledTime.Min = tt.Min;
                Simulator.ARfactory->airlines[ii].aircrafts[j].ScheduledTime.Sec = tt.Sec;
                Allocated = true;
                ars = &(Simulator.ARfactory->airlines[ii].aircrafts[j]);
                // here i push the aircraft in current aircrafts
              //  pthread_mutex_lock(&currentacs_mutex);
                currentacs.push_back(ars);
             //   pthread_mutex_unlock(&currentacs_mutex);
                break;
            }
        }
        if (!Allocated) {
            strcpy(buffer_out, "Flight Not Created System Error:: \n");
            strcat(buffer_out, fn.c_str());
        }
        else {
            strcpy(buffer_out, "Flight Created Successfully::  \n");
            strcat(buffer_out, fn.c_str());
            cout<<"HEHE\n";
            pthread_t threadFLIGHT;
            if(arrival){
                ars->ArrivalT_DepartureF=true;
                pthread_create(&threadFLIGHT, nullptr, FUNCPLANEarrival, (void*)ars);
            }
            else if(landing){
                ars->ArrivalT_DepartureF=false;
                pthread_create(&threadFLIGHT, nullptr, FUNCPLANEdeparture, (void*)ars);
            }
            cout<<"NANA\n";
        }


       

         
        
        return 1;
    }
    else if (i==3){
    // now ask the user for the airline 
     typeofac tpnew;
    cout<<"Airplane Type\n1.Commercial\n2.Cargo\n3.VIP\n4.Emergency\nchoice:";
    int newn;
        cin>>newn;
        switch (newn){
            case 1:
                
                tpnew=typeofac::Commercial;

                break;
            case 2:
                tpnew=typeofac::Cargo;
                
                break;
            case 3:
                
                tpnew=typeofac::VIP;
                break;
            case 4:
                tpnew=typeofac::Emergency;
                break;
            default:
                tpnew=typeofac::Commercial;
                break;
        }
        string arnew;
        if(tpnew==typeofac::Cargo){
            cout<<"Airline:\n1.Fed Ex\n2.Blue Dart\n choice:";
            cin>>newn;
            switch (newn){
                case 1:
                arnew="FedEx";
                break;
                case 2:
                arnew="Blue Dart";
                break;
            }
        }
        else if(tpnew==typeofac::Commercial){
            cout<<"Airline:\n1.PIA\n2.AirBlue\n choice:";
            cin>>newn;
            switch (newn){
                case 1:
                arnew="PIA";
                break;
                case 2:
                arnew="AirBlue";
                break;
            }
        }
        else if(tpnew==typeofac::Emergency){
            cout<<"Airline:\n1.Pakistan Airforce\n2.AghaKhan Air\n choice:";
            cin>>newn;
            switch (newn){
                case 1:
                arnew="Pakistan Airforce";
                break;
                case 2:
                arnew="AghaKhan Air";
                break;
            }
        }
        // now we have the name of airline , so display the violations
        cout<<"Your following aircrafts faced the violations: "<<endl<<endl;
        for (int i=0 ; i<6 ; i++){
        
        if(arnew==Simulator.ARfactory->airlines[i].name){
        	// display the avn violations
        	
        	for (int j=0 ; j<Simulator.ARfactory->airlines[i].avn.size(); i++){
        		Simulator.ARfactory->airlines[i].avn[j]->display();
        		cout<<"\n\n";
        	}
        }
        }
        return 3;
    }
    else{
        
        return i;
    }
    return i;
}

*/
int input(char* buffer_out) {
    int i = 1;
    std::cout << "Welcome to Airport Simulation!" << std::endl;
    std::cout << "Menu:\n0.Exit\n1.Input\n2.Display Buffer States\n3.Show and Pay Violations\nValue: ";
    std::cin >> i;
    if (i == 0) {
        bufferHassValue = true;
        snprintf(buffer_out, sizebuff, "exit");
        return 0;
    } else if (i == 1) {
        std::string fn, ar;
        typeofac tp;
        int n;
        std::cout << "Input Flight Number!";
        std::cin >> fn;
        std::cout << "Airplane Type\n1.Commercial\n2.Cargo\n3.VIP\n4.Emergency\nchoice:";
        std::cin >> n;
        switch (n) {
            case 1: tp = typeofac::Commercial; break;
            case 2: tp = typeofac::Cargo; break;
            case 3: tp = typeofac::VIP; break;
            case 4: tp = typeofac::Emergency; break;
            default: tp = typeofac::Commercial; break;
        }
        if (tp == typeofac::Cargo) {
            std::cout << "Airline:\n1.Fed Ex\n2.Blue Dart\n choice:";
            std::cin >> n;
            ar = (n == 1) ? "FedEx" : "Blue Dart";
        } else if (tp == typeofac::Commercial) {
            std::cout << "Airline:\n1.PIA\n2.AirBlue\n choice:";
            std::cin >> n;
            ar = (n == 1) ? "PIA" : "AirBlue";
        } else if (tp == typeofac::Emergency) {
            std::cout << "Airline:\n1.Pakistan Airforce\n2.AghaKhan Air\n choice:";
            std::cin >> n;
            ar = (n == 1) ? "Pakistan Airforce" : "AghaKhan Air";
        }
        bool arrival = false, landing = false;
        std::cout << "State 1. Arrival 2. Departure \nChoice: ";
        std::cin >> n;
        std::string st = (n == 1) ? "Arrival" : "Departure";
        if (n == 1) arrival = true;
        else landing = true;

        FlightPhase ph;
        flightdirection fd;
        if (st == "Arrival") {
            std::cout << "Enter Phase:\n1.Holding\n2.Approach\nchoice: ";
            std::cin >> n;
            ph = (n == 1) ? FlightPhase::Holding : FlightPhase::Approach;
            fd = flightdirection::South;
        } else {
            std::cout << "Enter Phase:\n1.Gate\n2.Taxi\nchoice: ";
            std::cin >> n;
            ph = (n == 1) ? FlightPhase::Gate : FlightPhase::Taxi;
            fd = flightdirection::West;
        }
        TimeForm tt;
        std::cout << "Enter ScheduledTime [hh ]: ";
        std::cin >> tt.Hour;
        std::cout << "Enter ScheduledTime mm ]: ";
        std::cin >> tt.Min;
        std::cout << "Enter ScheduledTime [ ss]: ";
        std::cin >> tt.Sec;

        int ii;
        for (ii = 0; ii < 6; ii++) {
            if (Simulator.ARfactory->airlines[ii].name == ar)
                break;
        }
        if (ii == 6) {
            snprintf(buffer_out, sizebuff, "Airline %s not found\n", ar.c_str());
            return 1;
        }

        bool Allocated = false;
        Aircraft* ars = nullptr;
        for (int j = 0; j < Simulator.ARfactory->airlines[ii].noofaircrafts; j++) {
            if (!Simulator.ARfactory->airlines[ii].aircrafts[j].isactive()) {
                Simulator.ARfactory->airlines[ii].aircrafts[j].active = true;
                Simulator.ARfactory->airlines[ii].aircrafts[j].ID = fn;
                Simulator.ARfactory->airlines[ii].aircrafts[j].type = tp;
                Simulator.ARfactory->airlines[ii].aircrafts[j].currentphase = ph;
                Simulator.ARfactory->airlines[ii].aircrafts[j].fd = fd;
                Simulator.ARfactory->airlines[ii].aircrafts[j].Airline = ar;
                Simulator.ARfactory->airlines[ii].aircrafts[j].setpriority();
                Simulator.ARfactory->airlines[ii].aircrafts[j].ScheduledTime = tt;
                Simulator.ARfactory->airlines[ii].aircrafts[j].x=0;
                Simulator.ARfactory->airlines[ii].aircrafts[j].y=0;
                Allocated = true;
                ars = &(Simulator.ARfactory->airlines[ii].aircrafts[j]);
                  pthread_mutex_lock(&currentacs_mutex);
        currentacs.push_back(ars);
        pthread_mutex_unlock(&currentacs_mutex);

                break;
            }
        }
        if (!Allocated) {
            snprintf(buffer_out, sizebuff, "Flight Not Created System Error:: %s\n", fn.c_str());
            return 1;
        }

     
        snprintf(buffer_out, sizebuff, "Flight Created Successfully:: %s\n", fn.c_str());
        output(buffer_out, sizebuff);

        pthread_t threadFLIGHT;
        if (arrival) {
            ars->ArrivalT_DepartureF = true;
            pthread_create(&threadFLIGHT, nullptr, FUNCPLANEarrival, (void*)ars);
            pthread_detach(threadFLIGHT);
        } else if (landing) {
            ars->ArrivalT_DepartureF = false;
            pthread_create(&threadFLIGHT, nullptr, FUNCPLANEdeparture, (void*)ars);
            pthread_detach(threadFLIGHT);
        }
        return 1;
    }
    else if (i==3){
    // now ask the user for the airline
     typeofac tpnew;
    cout<<"Airplane Type\n1.Commercial\n2.Cargo\n3.VIP\n4.Emergency\nchoice:";
    int newn;
        cin>>newn;
        switch (newn){
            case 1:
               
                tpnew=typeofac::Commercial;

                break;
            case 2:
                tpnew=typeofac::Cargo;
               
                break;
            case 3:
               
                tpnew=typeofac::VIP;
                break;
            case 4:
                tpnew=typeofac::Emergency;
                break;
            default:
                tpnew=typeofac::Commercial;
                break;
        }
        string arnew;
        if(tpnew==typeofac::Cargo){
            cout<<"Airline:\n1.Fed Ex\n2.Blue Dart\n choice:";
            cin>>newn;
            switch (newn){
                case 1:
                arnew="FedEx";
                break;
                case 2:
                arnew="Blue Dart";
                break;
            }
        }
        else if(tpnew==typeofac::Commercial){
            cout<<"Airline:\n1.PIA\n2.AirBlue\n choice:";
            cin>>newn;
            switch (newn){
                case 1:
                arnew="PIA";
                break;
                case 2:
                arnew="AirBlue";
                break;
            }
        }
        else if(tpnew==typeofac::Emergency){
            cout<<"Airline:\n1.Pakistan Airforce\n2.AghaKhan Air\n choice:";
            cin>>newn;
            switch (newn){
                case 1:
                arnew="Pakistan Airforce";
                break;
                case 2:
                arnew="AghaKhan Air";
                break;
            }
        }
        // now we have the name of airline , so display the violations
        cout<<"Your following aircrafts faced the violations: "<<endl<<endl;
        int i=0;
       
        for ( ; i<6 ; i++){
       
        if(arnew==Simulator.ARfactory->airlines[i].name){
        // display the avn violations
        for (int j=0 ; j<Simulator.ARfactory->airlines[i].avn.size(); j++){
        Simulator.ARfactory->airlines[i].avn[j]->display();
        }
       
        }
        }
       
        cout << "Do you want to pay your fines? (Y/n)" << endl;
char a;
cin >> a;
if (a == 'Y') {
    cout << "Enter the challan id you want to pay: ";
    int idd;
    cin >> idd;
   
    // Find the airline with the given name
    int foundAirlineIndex = -1;
    for (int i = 0; i < 6; i++) {
        if (arnew == Simulator.ARfactory->airlines[i].name) {
            foundAirlineIndex = i;
            break;
        }
    }
   
    if (foundAirlineIndex != -1) {
        bool found = false;
        for (int j = 0; j < Simulator.ARfactory->airlines[foundAirlineIndex].avn.size(); j++) {
            if (idd == Simulator.ARfactory->airlines[foundAirlineIndex].avn[j]->challanid) {
                cout << "Your amount to be paid is: " <<
                    Simulator.ARfactory->airlines[foundAirlineIndex].avn[j]->amount << endl;
                cout << "Confirm to pay (Press Y to pay / Press n to cancel): ";
                cin >> a;
                if (a == 'Y') {
                    cout << "Fine is paid" << endl;
                    // Store in historical records and mark as paid
                    Simulator.ARfactory->airlines[foundAirlineIndex].avn[j]->paymentstatus = 1;
                    AVN* temp = Simulator.ARfactory->airlines[foundAirlineIndex].avn[j];
                    Simulator.ARfactory->airlines[foundAirlineIndex].historicalavn.push_back(temp);
                    Simulator.ARfactory->airlines[foundAirlineIndex].avn.erase(
                        Simulator.ARfactory->airlines[foundAirlineIndex].avn.begin() + j);
                    found = true;
                    break;
                } else if (a == 'n') {
                    cout << "Fine is not paid, you still have " <<
                        Simulator.ARfactory->airlines[foundAirlineIndex].avn[j]->daysremaining <<
                        " days left to pay!" << endl;
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            cout << "No violation found with ID " << idd << endl;
        }
    } else {
        cout << "Airline not found!" << endl;
    }
} else if (a == 'n') {
    cout << "Returning back..." << endl;
}
       
       
       
        return 3;
    }
    // Handle other menu options...
   
   
    return i;
}

using namespace std;
int main(){


    pthread_mutex_init(&mutexOUT,NULL);
    pid_t OutfileProcess=fork();

    if(OutfileProcess==0){
        execlp("xterm", "xterm", "-e", "./output_handler", NULL); 
        cout<<"Output File not opened"<<endl;
        exit(0);
    }
    char** refferenceTObuff= &buffer_out;
    buffer_out=new char[sizebuff];
      pthread_t atcscontroller;
	if (pthread_create(&atcscontroller, NULL, atcsControllerMonitor, NULL) != 0) {
        std::cerr << "Failed to create ATCS controller thread: " << strerror(errno) << std::endl;
        return 1;
    }

    unlink(OutPipe);  // Remove existing pipe if any (safe to call even if it doesn't exist)
mkfifo(OutPipe, 0666);


    //calling sfml threads
    pthread_t RunwaySFMLthread;
    pthread_create(&RunwaySFMLthread, nullptr, RunwaySFML, nullptr);
    while(true){
        
        

        int b=input(buffer_out);
        output(buffer_out,sizebuff);
        if(b==0)
            break;
    }
    cout<<"closing main"<<endl;
   // wait(NULL);
   unlink(OutPipe);
    return 0;
}
