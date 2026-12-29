#include <fcntl.h>
#include <unistd.h> 
#include <cstdio>
#include <iostream>
int main(){
    int fd ;
    fd = open("/proc/loadavg", O_RDONLY);
    
    if (fd == -1){
        perror("error opening file");
        return 1;
    }
    char buffer[128];
    ssize_t bytesRead = read(fd , buffer , sizeof(buffer)-1);    
    if (bytesRead == -1){
        perror("error reading file");
        close(fd);
        return 1;
    }
     buffer[bytesRead]= '\0';
     char token[32];
     int i =0;
     int fieldcount = 0;
     while(buffer[i]!='\0' && fieldcount < 5){
        while (buffer[i] == ' ' || buffer[i] == '\n'){
            i++;
        }
        int j = 0;
        while (buffer[i]!= '\0' && buffer[i] != ' ' && buffer[i] != '\n'){
            if(j < 31){
                token[j++] = buffer[i];
            }
            i++;
        }
        token[j] ='\0';
        if(j > 0){
            fieldcount++;
            switch (fieldcount){
            case 1: std::cout << "1m load: "   << token << std::endl; break;
            case 2: std::cout << "5m load: "   << token << std::endl; break;
            case 3: std::cout << "15m load: "  << token << std::endl; break;
            case 4:{
                std::cout << "running:" ;
                int k = 0;
                while (token[k] != '\0'){
                    if (token[k] == '/'){
                        std::cout << "\ntotal:" ;
                    }
                    else {
                        std::cout << token[k];
                    }
                    k++;
                }
             std::cout << std::endl; break;}
            case 5: std::cout << "last PID: "  << token << std::endl; break;
            }
        }
     }
    std::cout << "file opened successfully: " <<  fd << std::endl;
    std::cout << "Bytes read: " << bytesRead << std::endl;
    std::cout << "Content: " << buffer << std::endl;
    close(fd) ;
    return 0;
}