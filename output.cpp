#include<iostream>
#include<unistd.h>
#include <sys/stat.h>  // mkfifo
#include <fcntl.h>     // O_* constants
#include <unistd.h>    // read, write, close
#include <sys/wait.h>  // wait
#include <sys/types.h> 
#include <pthread.h> 
#include <string>
#include <cstring>
using namespace std;


bool isexit(char* buffer_out){
    if(buffer_out[0]=='e' && buffer_out[1]=='x' && buffer_out[2]=='i' && buffer_out[3]=='t' && buffer_out[4]=='\0')
        return true;
    return false;
}

int main(){
    const char* OutPipe= "Flight_Output";
    const int sizebuff=1000;
    char buffer_out[sizebuff]="";
    cout<<OutPipe<<endl;
    int fd = open(OutPipe,O_RDONLY);
    while(!isexit(buffer_out)){
        //sleep(0.1);
        for(int i=0;i<sizebuff;i++) buffer_out[i]='\0';
        memset(buffer_out, 0, sizebuff-1); 
        int bytes_read=read(fd,buffer_out,sizebuff-2);
        if(bytes_read>0)
            cout<<buffer_out<<endl;
    }
    
    close(fd);
    unlink(OutPipe);
    return 0;
}