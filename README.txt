Name: Josue Rivas Email: jrcandre@csu.fullerton.edu
I was the only one in my group
I am familiar with the functions in all three programs revolving the shell, parallel fetcher, and serial fetcher.
C++
The shell program runs normally but will terminate when "exit" is typed. The Serial fetcher will perform when "./serial" is typed in and parallel fetcher will run when "./parallel" is typed.
Serial Time: Real: 7.74592 Usr: 0sec 3041 m Sys: 0sec 0m
Parallel Time: Real: 5.07184 Usr: 0sec 1202m Sys: 0sec 2344m
 
 1. In the output of time, what is the difference between real, user, and sys times?
 
Real time revolves around the time the program initializes and terminates itself measured in the real world. Whatever the program may need such as user input, connecting to a network, and anything else it may need to complete the task is included in the time. System time involves the operating system, that is to say that when the code makes a request to the operating system, that time is recorded. User time involves timing everything besides the operating system time. The time that the CPU takes to execute is measured in user time.

2. Which is longer: user time or sys time? Use your knowledge to explain why.

For my program, using the serial fetcher gives out a longer user time and my parallel fetcher gives out a longer system time. The reason I believe the serial fetcher to give out a greater user time is because a child is created and then the parent waits for it before creating another. Each time a child performs an action, that contributes to user time. So the reason serial fetcher has a greater user time is because there are five segments where a child performs an action and then the parent can wait and create another and then that other child performs an action and so on and so forth. This is also the reason why parallel fetcher has a longer system time since that time is spent creating several children and because they all perform similar actions at the same time, this decreases user time. All of these children also use curl which also contributes to system time. 

3. When fetching all of the locations in the file, which fetcher finishes faster? Why do you think that is?

My code has parallel fetcher finishing a little faster and I believe that this is because it cuts down on user time by allowing the the children to run around the same time. Both programs need to create five children and have them use execlp() with curl so by cutting down on user time this makes it a little faster. 
4. Suppose one of the fetcher children crashes. Will this affect other children? Explain. What is your conclusion regarding the benefits or disadvantages of isolating each fetch task within a different process?

In my program if the children are created incorrectly it brings the entire program to a halt. If the children happen to fail using execlp() then it will print a message and continue with the next child that must perform a task. I believe one of the advantages of having several processes running is that if one process fails this will not interfere with the other processes and this also reduces the time of executing the program. Some disadvantages involve a potential deadlock if the processes wrestle for resources and another is complexity. An example is the parallel fetchers output is a bit tangled up as each process is intertwined with one another. 

I did not implement the extra credit
