//basic linux commands
1. Change your password to a password you would like to use for the remainder of the semester.
passwd

2. Display the system’s date.
date

3. Count the number of lines in the /etc/passwd file.
wc -l /etc/passwd

4. Find out who else is on the system.
who

5. Direct the output of the man pages for the date command to a file named mydate.
man date > mydate

6. Create a subdirectory called mydir.
mkdir mydir

7. Move the file mydate into the new subdirectory.
mv mydate mydir

8. Go to the subdirectory mydir and copy the file mydate to a new file called ourdate
cd mydir
cp mydate ourdate

9. List the contents of mydir.
ls
ls mydir

10. Do a long listing on the file ourdate and note the permissions.
ls -l ourdate

11. Display the name of the current directory starting from the root.
pwd

12. Move the files in the directory mydir back to your home directory.
mv * ~

13. Display the first 5 lines of mydate.
head -5 mydate

14. Display the last 8 lines of mydate.
tail -8 mydate

15. Remove the directory mydir.
rmdir mydir

16. Redirect the output of the long listing of files to a file named list.
ls -l > list

17. Select any 5 capitals of states in India and enter them in a file named capitals1. Choose 5 more capitals and enter them in a file named capitals2. Choose 5 more capitals and enter them in a file named capitals3. Concatenate all 3 files and redirect the output to a file named capitals.
nano capitals1
nano capitals2
nano capitals3
cat capitals1 capitals2 capitals3 > capitals

18. Concatenate the file capitals2 at the end of file capitals.
cat capitals2 >> capitals

19. Give read and write permissions to all users for the file capitals.
chmod 666 capitals

20. Give read permissions only to the owner of the file capitals. Open the file, make some changes and try to save it. What happens ?
chmod 400 capitals

21. Create an alias to concatenate the 3 files capitals1, capitals2, capitals3 and redirect the output to a file named capitals. Activate the alias and make it run.
alias combine='cat capitals1 capitals2 capitals3 > capitals'

22. Find out the number of times the string “the” appears in the file mydate.
grep -o "the" mydate | wc -l

23. Find out the line numbers on which the string “date” exists in mydate.
grep -n "date" mydate

24. Print all lines of mydate except those that have the letter “i” in them.
grep -v "i" mydate

25. List the words of 4 letters from the file mydate.
grep -o '\b....\b' mydate

26. List 5 states in north east India in a file mystates. List their corresponding capitals in a file mycapitals. Use the paste command to join the 2 files.
nano mystates

27. Use the cut command to print the 1 st and 3 rd columns of the /etc/passwd file for all students in this class.
cut -d ":" -f1,3 /etc/passwd

28. Count the number of people logged in and also trap the users in a file using the tee command.
who | tee users.txt | wc -l

29. Convert the contents of mystates into uppercase.
tr 'a-z' 'A-Z' < mystates

30. Create any two files & display the common values between them.
nano file1
nano file2
comm -12 file1 file2


//advance linux cmds

Advanced Linux Command 
PRN Number	Student Name	Year	Division	Roll No	Email Id	Gender
12110382
INGLE AKASH SWARUP	SY	CS-B	32	akash.ingle21@vit.edu
Male
12111286
JAYAPPA ATHARVA VIJAY	SY	CS-B	40	atharva.jayappa21@vit.edu
Male
12111284
JOSHI PRANAV JAYANT	SY	CS-B	43	pranav.joshi21@vit.edu
Male
12111281
KETKAR OJAS DEVENDRA	SY	CS-B	56	ojas.ketkar211@vit.edu
Male
12010017
Pavan Kumar Sanjay	TY	CS-C	26	pavan.sanjay20@vit.edu
Male
12010870
PAWAR OMKAR VIKAS	TY	CS-C	28	omkar.pawar20@vit.edu
Male
12011408
PRANITA PRASHANT MASKE	TY	CS-C	41	pranita.maske20@vit.edu
Female
12120031
BHAGWAT AKASH DAULAT	TY	CS-C	55	akash.bhagwat21@vit.edu
Male
12120039
GAIKWAD UDAYAN FATHESINGH	TY	CS-C	62	udayan.gaikwad21@vit.edu
Male
12120014
INAMDAR SANIYA AJIJ	TY	CS-C	64	saniya.inamadar21@vit.edu
Female
12120050
KAPSE SHREYAS SANTOSH	TY	CS-C	69	shreyas.kapse21@vit.edu
Male
12120033
MUKTA PATIL	TY	CS-C	72	patil.mukta21@vit.edu
Male
11910490
KOLPE SAKET PRADIP	BTech	CS-B	16	saket.kolpe19@vit.edu
Male
12020233
PAWAR GAURAV PRABHAKAR	BTech	CS-C	28	gaurav.pawar20@vit.edu
Male
11910590
RINGNEKAR VARUN DEEPAK	BTech	CS-D	2	varun.ringnekar19@vit.edu
Male
11910541
SATDEVE HARSH SHAILESH	BTech	CS-D	9	harsh.satdeve19@vit.edu
Male
11910157
SAMARTH GAJANAN GAWANDE	BTech	CS-D	7	SAMARTH.GAWANDE19@vit.edu
Male
11911020
SURANGALIKAR KIRTISH NITIN	BTech	CS-D	13	kirtish.surangalikar19@vit.edu
Male
11911229
PATIL PRADYUMN NARENDRA	BTech	CS-C-3	11	pradyumn.patil19@vit.edu
Male



1.	Create Student record text file as “Student1” for given input student details.
nano Student1

2.	Find out Btech student from “Student1” file and save the content into “Btech” file
grep "BTech" Student1 > Btech

3.	Find out TY student from “Student1” file and save the content into “TY” file
grep "TY" Student1 > TY

4.	Find out SY student from “Student1” file and save the content into “SY” file
grep "SY" Student1 > SY

5.	Combine SY and TY students from “Student1” file and save the content into “SYTY” file
cat SY TY > SYTY

6.	Sort the file based on Roll No. and save content into “Student2” file.
sort -k5 -n Student1 > Student2

7.	Compare “Student1” file with “Btech” file and save content into “Student2” file.
cmp Student1 Btech > Student2
diff Student1 Btech > Student2

8.	Find out PRN NO, Student Name, Year and Division field data from “Student1” file.And save into “Student3” file.
cut -f1-4 Student1 > Student3

9.	Find out PRN NO, Student Name, Year and Division field data from “Student1” file.and save into “Student3” file.
cut -f1-4 Student1 > Student3

10.	Find out Roll No., Email Id and Gender field date from “Student1” file and save into “Student4” file.
cut -f5-7 Student1 > Student4

11.	Combine “Student3” and “Student4” file and save content into “Student5” file.
paste Student3 Student4 > Student5

12.	Convert “Student1” content into Uppercase Letter and save into “Student6” file Compare “Student1” and “BTech” file and save content into “Student7” file.
tr 'a-z' 'A-Z' < Student1 > Student6

13.	Find out difference between “Student1” and “Btech” file and Save into “Student 8” file.     
diff Student1 Btech > Student8

14.	Find out common between “Student1” and “Btech” file and save content into “Student9” file.
comm -12 Student1 Btech > Student9

15.	Remove user and group of “SY” file read and write permission file.Assign read, write, execute permission to user and others of “SY” file Display count of male students from “Student1” file.
chmod go-rw SY
chmod 707 SY
grep -c "Male" Student1

16.	Find out Name of student field data from “Student1” file and redirect output to count
cut -f2 Student1 > count

17.	Number of students in “Student1” file.
wc -l Student1

18.	Find out file and directory in current path and trap this output in userfile as “ufile”. Also Display count of number of directories and files in current path. (Use only one command).
find . | tee ufile | wc -l



//shell scripting 
//1. Shell script to execute ls, date, pwd repetitively
#!/bin/bash

while true
do
    ls
    date
    pwd
    sleep 2
done


//2. Assign value to variable and display with/without $
#!/bin/bash

name="Ishwari"

echo name
echo $name


//3. Variables are untyped
#!/bin/bash

a=10
echo $a

a="hello"
echo $a


//4. Accept numbers from keyboard
#!/bin/bash

read -p "Enter first number: " a
read -p "Enter second number: " b

echo "First number is $a"
echo "Second number is $b"


//5. Accept numbers from command line arguments
#!/bin/bash

echo "First number is $1"
echo "Second number is $2"

Run:

./file.sh 10 20


//6. Display SHELL, PATH, HOME variables
#!/bin/bash

echo "Shell: $SHELL"
echo "Path: $PATH"
echo "Home: $HOME"


//7. Create two files using user input
#!/bin/bash

read -p "Enter first filename: " f1
read -p "Enter second filename: " f2

touch $f1
touch $f2

echo "Files created"


//8. Create two directories using command line arguments
#!/bin/bash

mkdir $1
mkdir $2

echo "Directories created"

Run:

./file.sh dir1 dir2


//& 10. Copy content from one file to another
#!/bin/bash

cp $1 $2

echo "Content copied"

Run:

./file.sh file1 file2


//11 & 12. Rename file using command line arguments
#!/bin/bash

mv $1 $2

echo "File renamed"

Run:

./file.sh old.txt new.txt


//13. Arithmetic operations for integer data
#!/bin/bash

read -p "Enter first number: " a
read -p "Enter second number: " b

echo "Addition = $((a+b))"
echo "Subtraction = $((a-b))"
echo "Multiplication = $((a*b))"
echo "Division = $((a/b))"


//14. Arithmetic operations for float data
#!/bin/bash

read -p "Enter first number: " a
read -p "Enter second number: " b

echo "Addition = $(echo "$a + $b" | bc)"
echo "Subtraction = $(echo "$a - $b" | bc)"
echo "Multiplication = $(echo "$a * $b" | bc)"
echo "Division = $(echo "scale=2; $a / $b" | bc)"


//shell scripting
//1. Check number greater than 10
#!/bin/bash

read -p "Enter number: " num

if [ $num -gt 10 ]
then
    echo "Number is greater than 10"
else
    echo "Number is not greater than 10"
fi


//2. Check file exists, otherwise create it
#!/bin/bash

read -p "Enter filename: " file

if [ -f "$file" ]
then
    echo "File exists"
else
    touch "$file"
    echo "File created"
fi


//3. Check first argument is directory or not
#!/bin/bash

if [ -d "$1" ]
then
    echo "$1 is directory"
else
    mkdir "$2"
    echo "Directory $2 created"
fi

Run:

./file.sh dir1 newdir


//4. Check total arguments greater than 5
#!/bin/bash

if [ $# -gt 5 ]
then
    echo "Too many arguments"
else
    echo "Arguments are acceptable"
fi


//5. Check argument is file or directory
#!/bin/bash

if [ -f "$1" ]
then
    echo "It is a file"

elif [ -d "$1" ]
then
    echo "It is a directory"

else
    echo "Does not exist"
fi


//6. Check month is August or October
#!/bin/bash

read -p "Enter month name: " month

if [ "$month" = "August" ] || [ "$month" = "October" ]
then
    echo "Correct month"
else
    echo "Wrong month"
fi


//7. Check whether file or directory exists
#!/bin/bash

read -p "Enter name: " name

if [ -f "$name" ] || [ -d "$name" ]
then
    echo "Exists"
else
    echo "Does not exist"
fi


//8. Check file exists and readable
#!/bin/bash

read -p "Enter filename: " file

if [ -f "$file" ] && [ -r "$file" ]
then
    echo "File exists and readable"
else
    echo "File not readable or not exists"
fi


//9. Check current month is August
#!/bin/bash

month=$(date +%B)

if [ "$month" = "August" ]
then
    echo "Current month is August"
else
    echo "Current month is not August"
fi


//10. Check current user is root or regular
#!/bin/bash

if [ $UID -eq 0 ]
then
    echo "Root user"
else
    echo "Regular user"
fi


//11. Check total arguments
#!/bin/bash

if [ $# -gt 3 ]
then
    echo "Arguments are:"
    echo "$@"
else
    echo "type more next time"
fi





//1.	Draw the Gantt charts and compute the finish time, turnaround time and waiting time for the following algorithms:  a. First come First serve b. Shortest Job First 

// 1. Draw the Gantt charts and compute the Finish Time,
// Turnaround Time and Waiting Time for:
// a) FCFS
// b) SJF Non-Preemptive
// c) SJF Preemptive (SRTF)

#include <iostream>
using namespace std;

int main()
{
    int choice, n;

    cout << "1. FCFS\n";
    cout << "2. SJF Non-Preemptive\n";
    cout << "3. SJF Preemptive\n";

    cout << "Enter your choice: ";
    cin >> choice;

    cout << "\nEnter number of processes: ";
    cin >> n;

    int pid[50], at[50], bt[50];
    int ct[50], tat[50], wt[50];

    for (int i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        cout << "\nEnter Arrival Time of P" << pid[i] << ": ";
        cin >> at[i];

        cout << "Enter Burst Time of P" << pid[i] << ": ";
        cin >> bt[i];
    }

    // ================= FCFS =================
    if (choice == 1)
    {
        if (at[0] == 0)
            ct[0] = bt[0];
        else
            ct[0] = at[0] + bt[0];

        for (int i = 1; i < n; i++)
        {
            if (ct[i - 1] < at[i])
                ct[i] = at[i] + bt[i];
            else
                ct[i] = ct[i - 1] + bt[i];
        }

        cout << "\n========== FCFS ==========\n";

        float avgWT = 0, avgTAT = 0;

        cout << "\nP\tAT\tBT\tFT\tTAT\tWT\n";

        for (int i = 0; i < n; i++)
        {
            tat[i] = ct[i] - at[i];
            wt[i] = tat[i] - bt[i];

            cout << "P" << pid[i] << "\t"
                 << at[i] << "\t"
                 << bt[i] << "\t"
                 << ct[i] << "\t"
                 << tat[i] << "\t"
                 << wt[i] << endl;

            avgWT += wt[i];
            avgTAT += tat[i];
        }

        cout << "\nAverage Turnaround Time = " << avgTAT / n;
        cout << "\nAverage Waiting Time = " << avgWT / n;

        // Gantt Chart
        cout << "\n\nGantt Chart:\n";

        for (int i = 0; i < n; i++)
            cout << "| P" << pid[i] << " ";

        cout << "|\n0";

        for (int i = 0; i < n; i++)
            cout << "\t" << ct[i];
    }

    // ============ SJF NON PREEMPTIVE ============
    else if (choice == 2)
    {
        int done[50] = {0};
        int seq[50], k = 0;

        int completed = 0;
        int currTime = 0;

        while (completed < n)
        {
            int idx = -1;

            for (int i = 0; i < n; i++)
            {
                if (at[i] <= currTime && done[i] == 0)
                {
                    if (idx == -1 || bt[i] < bt[idx])
                        idx = i;
                }
            }

            if (idx == -1)
            {
                currTime++;
            }
            else
            {
                seq[k++] = pid[idx];

                currTime += bt[idx];

                ct[idx] = currTime;

                done[idx] = 1;
                completed++;
            }
        }

        cout << "\n====== SJF NON PREEMPTIVE ======\n";

        float avgWT = 0, avgTAT = 0;

        cout << "\nP\tAT\tBT\tFT\tTAT\tWT\n";

        for (int i = 0; i < n; i++)
        {
            tat[i] = ct[i] - at[i];
            wt[i] = tat[i] - bt[i];

            cout << "P" << pid[i] << "\t"
                 << at[i] << "\t"
                 << bt[i] << "\t"
                 << ct[i] << "\t"
                 << tat[i] << "\t"
                 << wt[i] << endl;

            avgWT += wt[i];
            avgTAT += tat[i];
        }

        cout << "\nAverage Turnaround Time = " << avgTAT / n;
        cout << "\nAverage Waiting Time = " << avgWT / n;

        // Gantt Chart
        cout << "\n\nGantt Chart:\n|";

        for (int i = 0; i < k; i++)
            cout << " P" << seq[i] << " |";

        cout << endl;
    }

    // ============ SJF PREEMPTIVE (SRTF) ============
    else if (choice == 3)
    {
        int rt[50];
        int seq[500], timeMark[500];

        for (int i = 0; i < n; i++)
            rt[i] = bt[i];

        int completed = 0;
        int currTime = 0;

        int k = 0;
        int last = -1;

        while (completed < n)
        {
            int idx = -1;

            for (int i = 0; i < n; i++)
            {
                if (at[i] <= currTime && rt[i] > 0)
                {
                    if (idx == -1 || rt[i] < rt[idx])
                        idx = i;
                }
            }

            // CPU Idle
            if (idx == -1)
            {
                currTime++;
            }
            else
            {
                if (last != idx)
                {
                    seq[k] = pid[idx];
                    timeMark[k] = currTime;
                    k++;
                    last = idx;
                }

                rt[idx]--;
                currTime++;

                if (rt[idx] == 0)
                {
                    ct[idx] = currTime;
                    completed++;
                }
            }
        }

        cout << "\n====== SJF PREEMPTIVE ======\n";

        float avgWT = 0, avgTAT = 0;

        cout << "\nP\tAT\tBT\tFT\tTAT\tWT\n";

        for (int i = 0; i < n; i++)
        {
            tat[i] = ct[i] - at[i];
            wt[i] = tat[i] - bt[i];

            cout << "P" << pid[i] << "\t"
                 << at[i] << "\t"
                 << bt[i] << "\t"
                 << ct[i] << "\t"
                 << tat[i] << "\t"
                 << wt[i] << endl;

            avgWT += wt[i];
            avgTAT += tat[i];
        }

        cout << "\nAverage Turnaround Time = " << avgTAT / n;
        cout << "\nAverage Waiting Time = " << avgWT / n;

        // Gantt Chart
        cout << "\n\nGantt Chart:\n|";

        for (int i = 0; i < k; i++)
            cout << " P" << seq[i] << " |";

        cout << "\n" << timeMark[0];

        for (int i = 1; i < k; i++)
            cout << "\t" << timeMark[i];

        cout << "\t" << currTime;
    }

    else
    {
        cout << "Invalid Choice";
    }

    return 0;
}


// 2. 1.	Draw the Gantt charts and compute the finish time, turnaround time and waiting time for the following algorithms:  a. First come First serve b. Round- Robin

// 1. Draw the Gantt charts and compute the Finish Time,
// Turnaround Time and Waiting Time for:
// a) FCFS
// b) Round Robin

#include <iostream>
using namespace std;

int main()
{
    int choice, n;

    cout << "1. FCFS\n";
    cout << "2. Round Robin\n";

    cout << "Enter your choice: ";
    cin >> choice;

    cout << "\nEnter number of processes: ";
    cin >> n;

    int pid[50], at[50], bt[50];
    int ct[50], tat[50], wt[50];

    for (int i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        cout << "\nEnter Arrival Time of P" << pid[i] << ": ";
        cin >> at[i];

        cout << "Enter Burst Time of P" << pid[i] << ": ";
        cin >> bt[i];
    }

    // ================= FCFS =================
    if (choice == 1)
    {
        if (at[0] == 0)
            ct[0] = bt[0];
        else
            ct[0] = at[0] + bt[0];

        for (int i = 1; i < n; i++)
        {
            if (ct[i - 1] < at[i])
                ct[i] = at[i] + bt[i];
            else
                ct[i] = ct[i - 1] + bt[i];
        }

        cout << "\n========== FCFS ==========\n";

        float avgWT = 0, avgTAT = 0;

        cout << "\nP\tAT\tBT\tFT\tTAT\tWT\n";

        for (int i = 0; i < n; i++)
        {
            tat[i] = ct[i] - at[i];
            wt[i] = tat[i] - bt[i];

            cout << "P" << pid[i] << "\t"
                 << at[i] << "\t"
                 << bt[i] << "\t"
                 << ct[i] << "\t"
                 << tat[i] << "\t"
                 << wt[i] << endl;

            avgWT += wt[i];
            avgTAT += tat[i];
        }

        cout << "\nAverage Turnaround Time = " << avgTAT / n;
        cout << "\nAverage Waiting Time = " << avgWT / n;

        // Gantt Chart
        cout << "\n\nGantt Chart:\n";

        for (int i = 0; i < n; i++)
            cout << "| P" << pid[i] << " ";

        cout << "|\n0";

        for (int i = 0; i < n; i++)
            cout << "\t" << ct[i];
    }

    // ================= ROUND ROBIN =================
    else if (choice == 2)
    {
        int tq;

        cout << "\nEnter Time Quantum: ";
        cin >> tq;

        int rt[50];

        for (int i = 0; i < n; i++)
            rt[i] = bt[i];

        int currTime = 0;
        int completed = 0;

        int seq[500], timeMark[500];
        int k = 0;

        while (completed < n)
        {
            bool found = false;

            for (int i = 0; i < n; i++)
            {
                if (at[i] <= currTime && rt[i] > 0)
                {
                    found = true;

                    seq[k] = pid[i];
                    timeMark[k] = currTime;
                    k++;

                    if (rt[i] > tq)
                    {
                        currTime += tq;
                        rt[i] -= tq;
                    }
                    else
                    {
                        currTime += rt[i];
                        rt[i] = 0;

                        ct[i] = currTime;
                        completed++;
                    }
                }
            }

            // CPU Idle
            if (!found)
                currTime++;
        }

        cout << "\n========== ROUND ROBIN ==========\n";

        float avgWT = 0, avgTAT = 0;

        cout << "\nP\tAT\tBT\tFT\tTAT\tWT\n";

        for (int i = 0; i < n; i++)
        {
            tat[i] = ct[i] - at[i];
            wt[i] = tat[i] - bt[i];

            cout << "P" << pid[i] << "\t"
                 << at[i] << "\t"
                 << bt[i] << "\t"
                 << ct[i] << "\t"
                 << tat[i] << "\t"
                 << wt[i] << endl;

            avgWT += wt[i];
            avgTAT += tat[i];
        }

        cout << "\nAverage Turnaround Time = " << avgTAT / n;
        cout << "\nAverage Waiting Time = " << avgWT / n;

        // Gantt Chart
        cout << "\n\nGantt Chart:\n|";

        for (int i = 0; i < k; i++)
            cout << " P" << seq[i] << " |";

        cout << "\n" << timeMark[0];

        for (int i = 1; i < k; i++)
            cout << "\t" << timeMark[i];

        cout << "\t" << currTime;
    }

    else
    {
        cout << "Invalid Choice";
    }

    return 0;
}


//
// 3. Draw the Gantt charts and compute the Finish Time,
// Turnaround Time and Waiting Time for:
// a) Priority Preemptive
// b) Priority Non-Preemptive
// c) SJF Non-Preemptive

#include <iostream>
using namespace std;

int main()
{
    int choice, n;

    cout << "1. Priority Preemptive\n";
    cout << "2. Priority Non-Preemptive\n";
    cout << "3. SJF Non-Preemptive\n";

    cout << "Enter your choice: ";
    cin >> choice;

    cout << "\nEnter number of processes: ";
    cin >> n;

    int pid[50], at[50], bt[50], pr[50];
    int ct[50], tat[50], wt[50];

    for (int i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        cout << "\nEnter Arrival Time of P" << pid[i] << ": ";
        cin >> at[i];

        cout << "Enter Burst Time of P" << pid[i] << ": ";
        cin >> bt[i];

        cout << "Enter Priority of P" << pid[i] << ": ";
        cin >> pr[i];
    }

    // ================= PRIORITY PREEMPTIVE =================
    if (choice == 1)
    {
        int rt[50];

        for (int i = 0; i < n; i++)
            rt[i] = bt[i];

        int completed = 0;
        int currTime = 0;

        int seq[500], timeMark[500];
        int k = 0;
        int last = -1;

        while (completed < n)
        {
            int idx = -1;

            for (int i = 0; i < n; i++)
            {
                if (at[i] <= currTime && rt[i] > 0)
                {
                    // Smaller number = Higher priority
                    if (idx == -1 || pr[i] < pr[idx])
                        idx = i;
                }
            }

            if (idx == -1)
            {
                currTime++;
            }
            else
            {
                if (last != idx)
                {
                    seq[k] = pid[idx];
                    timeMark[k] = currTime;
                    k++;
                    last = idx;
                }

                rt[idx]--;
                currTime++;

                if (rt[idx] == 0)
                {
                    ct[idx] = currTime;
                    completed++;
                }
            }
        }

        cout << "\n====== PRIORITY PREEMPTIVE ======\n";

        float avgWT = 0, avgTAT = 0;

        cout << "\nP\tAT\tBT\tPR\tFT\tTAT\tWT\n";

        for (int i = 0; i < n; i++)
        {
            tat[i] = ct[i] - at[i];
            wt[i] = tat[i] - bt[i];

            cout << "P" << pid[i] << "\t"
                 << at[i] << "\t"
                 << bt[i] << "\t"
                 << pr[i] << "\t"
                 << ct[i] << "\t"
                 << tat[i] << "\t"
                 << wt[i] << endl;

            avgWT += wt[i];
            avgTAT += tat[i];
        }

        cout << "\nAverage Turnaround Time = " << avgTAT / n;
        cout << "\nAverage Waiting Time = " << avgWT / n;

        // Gantt Chart
        cout << "\n\nGantt Chart:\n|";

        for (int i = 0; i < k; i++)
            cout << " P" << seq[i] << " |";

        cout << "\n" << timeMark[0];

        for (int i = 1; i < k; i++)
            cout << "\t" << timeMark[i];

        cout << "\t" << currTime;
    }

    // ================= PRIORITY NON PREEMPTIVE =================
    else if (choice == 2)
    {
        int done[50] = {0};

        int completed = 0;
        int currTime = 0;

        int seq[50], k = 0;

        while (completed < n)
        {
            int idx = -1;

            for (int i = 0; i < n; i++)
            {
                if (at[i] <= currTime && done[i] == 0)
                {
                    // Smaller number = Higher priority
                    if (idx == -1 || pr[i] < pr[idx])
                        idx = i;
                }
            }

            if (idx == -1)
            {
                currTime++;
            }
            else
            {
                seq[k++] = pid[idx];

                currTime += bt[idx];

                ct[idx] = currTime;

                done[idx] = 1;
                completed++;
            }
        }

        cout << "\n====== PRIORITY NON PREEMPTIVE ======\n";

        float avgWT = 0, avgTAT = 0;

        cout << "\nP\tAT\tBT\tPR\tFT\tTAT\tWT\n";

        for (int i = 0; i < n; i++)
        {
            tat[i] = ct[i] - at[i];
            wt[i] = tat[i] - bt[i];

            cout << "P" << pid[i] << "\t"
                 << at[i] << "\t"
                 << bt[i] << "\t"
                 << pr[i] << "\t"
                 << ct[i] << "\t"
                 << tat[i] << "\t"
                 << wt[i] << endl;

            avgWT += wt[i];
            avgTAT += tat[i];
        }

        cout << "\nAverage Turnaround Time = " << avgTAT / n;
        cout << "\nAverage Waiting Time = " << avgWT / n;

        // Gantt Chart
        cout << "\n\nGantt Chart:\n|";

        for (int i = 0; i < k; i++)
            cout << " P" << seq[i] << " |";

        cout << endl;
    }

    // ================= SJF NON PREEMPTIVE =================
    else if (choice == 3)
    {
        int done[50] = {0};

        int completed = 0;
        int currTime = 0;

        int seq[50], k = 0;

        while (completed < n)
        {
            int idx = -1;

            for (int i = 0; i < n; i++)
            {
                if (at[i] <= currTime && done[i] == 0)
                {
                    if (idx == -1 || bt[i] < bt[idx])
                        idx = i;
                }
            }

            if (idx == -1)
            {
                currTime++;
            }
            else
            {
                seq[k++] = pid[idx];

                currTime += bt[idx];

                ct[idx] = currTime;

                done[idx] = 1;
                completed++;
            }
        }

        cout << "\n====== SJF NON PREEMPTIVE ======\n";

        float avgWT = 0, avgTAT = 0;

        cout << "\nP\tAT\tBT\tFT\tTAT\tWT\n";

        for (int i = 0; i < n; i++)
        {
            tat[i] = ct[i] - at[i];
            wt[i] = tat[i] - bt[i];

            cout << "P" << pid[i] << "\t"
                 << at[i] << "\t"
                 << bt[i] << "\t"
                 << ct[i] << "\t"
                 << tat[i] << "\t"
                 << wt[i] << endl;

            avgWT += wt[i];
            avgTAT += tat[i];
        }

        cout << "\nAverage Turnaround Time = " << avgTAT / n;
        cout << "\nAverage Waiting Time = " << avgWT / n;

        // Gantt Chart
        cout << "\n\nGantt Chart:\n|";

        for (int i = 0; i < k; i++)
            cout << " P" << seq[i] << " |";

        cout << endl;
    }

    else
    {
        cout << "Invalid Choice";
    }

    return 0;
}


//
// Program to Implement Banker's Algorithm

#include <iostream>
using namespace std;

int main()
{
    int n, m;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resources: ";
    cin >> m;

    int alloc[50][50], max[50][50], need[50][50];
    int avail[50];

    // Allocation Matrix
    cout << "\nEnter Allocation Matrix:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> alloc[i][j];
        }
    }

    // Max Matrix
    cout << "\nEnter Max Matrix:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> max[i][j];
        }
    }

    // Available Resources
    cout << "\nEnter Available Resources:\n";

    for (int i = 0; i < m; i++)
    {
        cin >> avail[i];
    }

    // Calculate Need Matrix
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    cout << "\nNeed Matrix:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cout << need[i][j] << " ";
        }
        cout << endl;
    }

    int finish[50] = {0};
    int safeSeq[50];

    int count = 0;

    while (count < n)
    {
        bool found = false;

        for (int i = 0; i < n; i++)
        {
            if (finish[i] == 0)
            {
                bool possible = true;

                for (int j = 0; j < m; j++)
                {
                    if (need[i][j] > avail[j])
                    {
                        possible = false;
                        break;
                    }
                }

                // Process can execute
                if (possible)
                {
                    for (int j = 0; j < m; j++)
                    {
                        avail[j] += alloc[i][j];
                    }

                    safeSeq[count] = i;
                    count++;

                    finish[i] = 1;
                    found = true;
                }
            }
        }

        // Unsafe State
        if (!found)
        {
            cout << "\nSystem is NOT in Safe State";
            return 0;
        }
    }

    // Safe State
    cout << "\nSystem is in Safe State";

    cout << "\nSafe Sequence: ";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << safeSeq[i];

        if (i != n - 1)
            cout << " -> ";
    }

    return 0;
}



//
1.	Write a program to implement FIFO Page Replacement Algorithm.

// Program to Implement FIFO Page Replacement Algorithm

#include <iostream>
using namespace std;

int main()
{
    int n, frames;

    cout << "Enter number of pages: ";
    cin >> n;

    int pages[50];

    cout << "Enter page reference string:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> pages[i];
    }

    cout << "Enter number of frames: ";
    cin >> frames;

    int frame[50];

    for (int i = 0; i < frames; i++)
    {
        frame[i] = -1;
    }

    int index = 0;
    int pageFault = 0;
    int pageHit = 0;

    cout << "\nPage\tFrames\n";

    for (int i = 0; i < n; i++)
    {
        bool found = false;

        // Check page hit
        for (int j = 0; j < frames; j++)
        {
            if (frame[j] == pages[i])
            {
                found = true;
                pageHit++;
                break;
            }
        }

        // Page Fault
        if (!found)
        {
            frame[index] = pages[i];

            index = (index + 1) % frames;

            pageFault++;
        }

        // Display frames
        cout << pages[i] << "\t";

        for (int j = 0; j < frames; j++)
        {
            if (frame[j] != -1)
                cout << frame[j] << " ";
            else
                cout << "- ";
        }

        if (found)
            cout << "Hit";
        else
            cout << "Fault";

        cout << endl;
    }

    cout << "\nTotal Page Faults = " << pageFault;
    cout << "\nTotal Page Hits = " << pageHit;

    return 0;
}


//
//2.	Write a program to implement LRU Page Replacement Algorithm.
// Program to Implement LRU Page Replacement Algorithm

#include <iostream>
using namespace std;

int main()
{
    int n, frames;

    cout << "Enter number of pages: ";
    cin >> n;

    int pages[50];

    cout << "Enter page reference string:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> pages[i];
    }

    cout << "Enter number of frames: ";
    cin >> frames;

    int frame[50], recent[50];

    for (int i = 0; i < frames; i++)
    {
        frame[i] = -1;
        recent[i] = -1;
    }

    int pageFault = 0;
    int pageHit = 0;

    cout << "\nPage\tFrames\n";

    for (int i = 0; i < n; i++)
    {
        bool found = false;

        // Check for page hit
        for (int j = 0; j < frames; j++)
        {
            if (frame[j] == pages[i])
            {
                found = true;
                recent[j] = i;   // Update recent use
                pageHit++;
                break;
            }
        }

        // Page Fault
        if (!found)
        {
            int pos = -1;

            // Find empty frame
            for (int j = 0; j < frames; j++)
            {
                if (frame[j] == -1)
                {
                    pos = j;
                    break;
                }
            }

            // If no empty frame, find least recently used
            if (pos == -1)
            {
                int min = recent[0];
                pos = 0;

                for (int j = 1; j < frames; j++)
                {
                    if (recent[j] < min)
                    {
                        min = recent[j];
                        pos = j;
                    }
                }
            }

            frame[pos] = pages[i];
            recent[pos] = i;

            pageFault++;
        }

        // Display frames
        cout << pages[i] << "\t";

        for (int j = 0; j < frames; j++)
        {
            if (frame[j] != -1)
                cout << frame[j] << " ";
            else
                cout << "- ";
        }

        if (found)
            cout << "Hit";
        else
            cout << "Fault";

        cout << endl;
    }

    cout << "\nTotal Page Faults = " << pageFault;
    cout << "\nTotal Page Hits = " << pageHit;

    return 0;
}


/* OS Course Project Phase 1 & Phase 2 -Sample Assignment Questions
1.	Consider the virtual machine with one general purpose register of 4 bytes, instruction register of 4 bytes, instruction counter of 2 bytes & toggle register of a bit. The instruction set consists of 7 instructions of 4 bytes each. (GD, PD, LR, SR, CR, BT & H). Consider the main memory of 200 words. Write a program with opcode & operand error. Write the OS code which execute this program and display errors. Consider block size as 10 words. [ Assume the program is already loaded in the main memory].
/*

#include <iostream>
using namespace std;

class OS
{
    char M[200][4], IR[4];
    int IC=0, PI=0;

public:

    void load()
    {
        // Program already loaded in memory

        // LR10
        M[0][0]='L'; M[0][1]='R';
        M[0][2]='1'; M[0][3]='0';

        // XX20 → Opcode Error
        M[1][0]='X'; M[1][1]='X';
        M[1][2]='2'; M[1][3]='0';

        // LRAB → Operand Error
        M[2][0]='L'; M[2][1]='R';
        M[2][2]='A'; M[2][3]='B';

        // H
        M[3][0]='H'; M[3][1]=' ';
    }

    void execute()
    {
        while(true)
        {
            for(int i=0;i<4;i++)
                IR[i]=M[IC][i];

            IC++;

            // Opcode check
            bool valid =
            ((IR[0]=='G'&&IR[1]=='D')||
             (IR[0]=='P'&&IR[1]=='D')||
             (IR[0]=='L'&&IR[1]=='R')||
             (IR[0]=='S'&&IR[1]=='R')||
             (IR[0]=='C'&&IR[1]=='R')||
             (IR[0]=='B'&&IR[1]=='T')||
             (IR[0]=='H'));

            if(!valid)
            {
                PI=1;
                cout<<"\nOpcode Error";
                break;
            }

            // Operand check
            if(IR[0]!='H')
            {
                if(IR[2]<'0'||IR[2]>'9'||
                   IR[3]<'0'||IR[3]>'9')
                {
                    PI=2;
                    cout<<"\nOperand Error";
                    break;
                }
            }

            if(IR[0]=='H')
            {
                cout<<"\nProgram Executed Successfully";
                break;
            }
        }
    }
};

int main()
{
    OS obj;
    obj.load();
    obj.execute();

    return 0;
}


/*2.	Consider the virtual machine with one general purpose register of 4 bytes, instruction register of 4 bytes, instruction counter of 2 bytes & toggle register of a bit. The instruction set consists of 7 instructions of 4 bytes each. (GD, PD, LR, SR, CR, BT & H). Consider the main memory of 400 words. Write a program to print welcome message in the input file. Given the page table entries [11, 23, 05]. Write the OS code which will convert the given virtual address (e.g. VA =12) in the real address. Consider the page size as 10 words.
*/

#include <iostream>
using namespace std;

class OS
{
    int pageTable[3] = {11, 23, 5};   // given page table entries
    int pageSize = 10;

public:
    int convertVAtoRA(int va)
    {
        int page = va / pageSize;
        int offset = va % pageSize;

        if (page < 0 || page > 2)
        {
            cout << "Page Fault / Invalid Virtual Address";
            return -1;
        }

        int frame = pageTable[page];
        int realAddress = frame * pageSize + offset;

        return realAddress;
    }
};

int main()
{
    OS obj;
    int va = 12;   // example virtual address

    int ra = obj.convertVAtoRA(va);

    if (ra != -1)
        cout << "Virtual Address = " << va << endl
             << "Real Address = " << ra << endl;

    return 0;
}


/*3.	Consider the virtual machine with one general purpose register of 4 bytes, instruction register of 4 bytes, instruction counter of 2 bytes & toggle register of a bit. The instruction set consists of 7 instructions of 4 bytes each. (GD, PD, LR, SR, CR, BT & H). Consider the main memory of 200 words. Add any arithmetic instruction in the given instruction set. Write a program using the new instruction. Write the OS code demonstrating execution of this program. [ Assume the program is already loaded in the main memory].
*/
#include <iostream>
using namespace std;

class OS
{
    char M[200][4], IR[4], R[4];
    int IC = 0;
    bool C = false;

public:
    void load()
    {
        // Program already loaded in memory
        // 0: LR10
        M[0][0] = 'L'; M[0][1] = 'R'; M[0][2] = '1'; M[0][3] = '0';

        // 1: AD11  (new arithmetic instruction)
        M[1][0] = 'A'; M[1][1] = 'D'; M[1][2] = '1'; M[1][3] = '1';

        // 2: PD20
        M[2][0] = 'P'; M[2][1] = 'D'; M[2][2] = '2'; M[2][3] = '0';

        // 3: H
        M[3][0] = 'H'; M[3][1] = ' ';
    }

    void execute()
    {
        while (true)
        {
            for (int i = 0; i < 4; i++)
                IR[i] = M[IC][i];

            IC++;

            if (IR[0] == 'L' && IR[1] == 'R')
            {
                int addr = (IR[2] - '0') * 10 + (IR[3] - '0');
                for (int i = 0; i < 4; i++)
                    R[i] = M[addr][i];
            }
            else if (IR[0] == 'A' && IR[1] == 'D')
            {
                int addr = (IR[2] - '0') * 10 + (IR[3] - '0');
                int x = 0, y = 0;

                for (int i = 0; i < 4; i++)
                {
                    if (R[i] >= '0' && R[i] <= '9')
                        x = x * 10 + (R[i] - '0');
                    if (M[addr][i] >= '0' && M[addr][i] <= '9')
                        y = y * 10 + (M[addr][i] - '0');
                }

                int sum = x + y;
                R[0] = (sum / 1000) % 10 + '0';
                R[1] = (sum / 100) % 10 + '0';
                R[2] = (sum / 10) % 10 + '0';
                R[3] = sum % 10 + '0';
            }
            else if (IR[0] == 'P' && IR[1] == 'D')
            {
                int addr = (IR[2] - '0') * 10 + (IR[3] - '0');
                for (int i = 0; i < 4; i++)
                    M[addr][i] = R[i];

                for (int i = addr; i < addr + 1; i++)
                    for (int j = 0; j < 4; j++)
                        cout << M[i][j];

                cout << endl;
            }
            else if (IR[0] == 'H')
            {
                cout << "Program terminated successfully" << endl;
                break;
            }
            else
            {
                cout << "Invalid Opcode" << endl;
                break;
            }
        }
    }
};

int main()
{
    OS obj;
    obj.load();

    // Sample data:
    // M[10] = 0012
    // M[11] = 0008
    // M[20] = blank
    obj.execute();
    return 0;
}

