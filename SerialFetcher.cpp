#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/time.h>
#include <stdio.h>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cstring>
#include <sys/resource.h>
using namespace std;

#define MAX_BUF_SIZE  200

float latitude;
float longitude;

int main()
{
    string cmdBuff;
    char finalURLBUFF;
    int size = 5;
    float *latArray = new float[size];
    float *longArray = new float[size];
    char* charArray = new char[11];

    char finalURLBuff[MAX_BUF_SIZE];
    string fileName = "";
    string fileNamePrefix = "File";

    struct timeval start_real, end_real;
    struct rusage start_usage, end_usage;

    gettimeofday(&start_real, nullptr);
    getrusage(RUSAGE_SELF, &start_usage);

    do
    {
        cerr << "cmd>";
        cin >> cmdBuff;
        
        if(cmdBuff != "exit")
        {   
            if(cmdBuff == "./serial")
            {
                ifstream myFile("input.txt");   // start of read text file 
                if(myFile.is_open())
                {
                    int numLines = 0;
                    while(myFile >> latitude >> longitude)  // stores info info into a dynamic array
                    {

                        latArray[numLines] = latitude;
                        longArray[numLines] = longitude;
                        numLines++; // counts the number of lines in text file
                    }

                    uid_t parent_uid = getuid();
                    gid_t parent_gid = getgid();
                    
                    int i = 0;
                    int fileNumName = 1;
                    while(i != numLines)
                    {
                        fileName = fileNamePrefix + to_string(fileNumName) + ".json"; 
                        copy(fileName.begin(), fileName.end(), charArray); 

                        pid_t pid = fork();   //create child

                        if(pid < 0)  // error creating child
                        {
                            perror("fork");
                            exit(1);
                        }
                        else if (pid == 0)
                        {     
                            uid_t child_uid = getuid();
                            gid_t child_gid = getgid();

                            cout << "child id: " << getpid() << endl;
                            cout << "parent id: " << getppid() << endl << endl;
                            cout << "child uid: " << child_uid << endl;
                            cout << "parent uid: " << parent_uid << endl << endl;
                            cout << "child gid: " << child_gid << endl;
                            cout << "parent gide: " << parent_gid << endl << endl;

                            snprintf(finalURLBuff, MAX_BUF_SIZE, "https://api.open-meteo.com/v1/forecast?latitude=%f&longitude=%f&current_weather=True",
                            latArray[i], longArray[i]);

                            execlp("/usr/bin/curl", "curl", "-o", charArray, finalURLBuff,NULL);
                            std::cerr << "execlp failed" << std::endl;
                        }
                        else
                        {
                            i++;
                            fileNumName++; 
                            wait(NULL);
                            
                        }

                    }
                        gettimeofday(&end_real, nullptr);
                        getrusage(RUSAGE_SELF, &end_usage);

                        long real_seconds = end_real.tv_sec - start_real.tv_sec;
                        long real_microseconds = end_real.tv_usec - start_real.tv_usec;
                        double real_time = real_seconds + real_microseconds / 1000000.0;

                        std::cout << "Real: " << real_time << endl;
                        std::cout << "Usr: " << end_usage.ru_utime.tv_sec << "sec " << end_usage.ru_utime.tv_usec << " m" << std::endl;
                        std::cout << "Sys: " << end_usage.ru_stime.tv_sec << "sec " << end_usage.ru_stime.tv_usec << " m" << std::endl << std::endl;

                }
                else
                {
                    cout << "No file has been found";
                    exit(1);

                }

            } //** END OF ./serial
            if(cmdBuff == "./time")
            {
                pid_t pid = fork();   //create child

                        if(pid < 0)  // error creating child
                        {
                            perror("fork");
                            exit(1);
                        }
                        else if (pid == 0)
                        {     
                            execlp("/usr/bin/time", "time", "./SerialFetcher", nullptr);
                            perror("execlp");
                        }
                        else 
                        {
                            wait(NULL);
                        }
            }
        }
    }
    while(cmdBuff!= "exit");

    delete[] latArray;
    delete[] longArray;
    delete[] charArray;

    return 0;

}

