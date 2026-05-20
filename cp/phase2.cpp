#include <iostream>
#include <fstream>
#include <cstring>
#include <ctime>
#include <cstdlib>

using namespace std;

class OS
{
private:
    class PCB
    {
    public:
        char JID[5];
        int TTL;
        int TLL;
    };

    char M[300][4];
    char IR[4], R[4];
    int IC;
    bool C;
    int PTR;
    int SI, PI, TI;
    int TTC, LLC;
    int TTL, TLL;
    bool terminated;
    bool used[30];

    ifstream input;
    ofstream output;

    PCB info;

    int currentLine;
    int flag;
    int Program_card_couter;
    int count;
    int key[30];
    int value[30];
    int key_index;

    int gen_address;
    int message;
    char str[100];
    int System_interrupt;

public:
    OS()
    {
        srand((unsigned)time(NULL));
        INIT();
    }

    void print_status()
    {
        cout << "\nIC IS " << IC << "\n";
        cout << "IR IS ";
        cout.write(IR, 4);
        cout << "\n";
        cout << "C IS " << C << "\n";
        cout << "R IS ";
        cout.write(R, 4);
        cout << "\n";
        cout << "PTR IS " << PTR << "\n";
        cout << "PI IS " << PI << "\n";
        cout << "TI IS " << TI << "\n";
        cout << "TTC IS " << TTC << "\n";
        cout << "TLC IS " << LLC << "\n";
    }

    int Allocate()
    {
        int address;
        while (1)
        {
            address = rand() % 30;
            if (!used[address])
            {
                break;
            }
        }
        used[address] = true;
        return address;
    }

    void print_generated_no()
    {
        cout << "\n\n";
        for (int i = 0; i < 30; i++)
        {
            if (used[i])
                cout << i << " ";
        }
        cout << "\n\n";
    }

    void print_memory_block()
    {
        cout << "Memory block is:\n\n";
        for (int i = 0; i < 300; i++)
        {
            if (i >= 100)
                cout << i << "  ";
            else if (i >= 10 && i < 100)
                cout << i << "   ";
            else
                cout << i << "    ";

            for (int j = 0; j < 4; j++)
            {
                cout << "|" << M[i][j];
            }
            cout << "|\n";
        }
    }

    void print_instruction_register()
    {
        for (int i = 0; i < 4; i++)
        {
            cout << IR[i];
        }
        cout << "\n";
    }

    void print_general_purpose_register()
    {
        for (int i = 0; i < 4; i++)
        {
            cout << R[i];
        }
        cout << "\n";
    }

    int Address_Map(int ic)
    {
        if (ic % 10 == 0 && ic != 0)
        {
            count++;
        }

        int address = (M[PTR + count][2] - '0') * 10 + (M[PTR + count][3] - '0');
        address = address * 10 + ic % 10;
        return address;
    }

    int mapAddress(int add)
    {
        if (IR[2] < '0' || IR[2] > '9' || IR[3] < '0' || IR[3] > '9')
        {
            PI = 2;
            message = 5;
            return -1;
        }

        if (IR[0] == 'B' && IR[1] == 'T')
        {
            return 0;
        }

        for (int i = 0; i <= key_index; i++)
        {
            if (key[i] == (add / 10) * 10)
            {
                return (value[i]) * 10 + add % 10;
            }
        }

        if ((IR[0] == 'G' && IR[1] == 'D') || (IR[0] == 'S' && IR[1] == 'R'))
        {
            key_index++;
            key[key_index] = add;
            value[key_index] = Allocate();
            int temp = value[key_index];

            M[PTR + Program_card_couter][0] = '1';
            M[PTR + Program_card_couter][3] = temp % 10 + '0';
            M[PTR + Program_card_couter][2] = temp / 10 + '0';
            Program_card_couter++;

            return value[key_index] * 10;
        }
        else
        {
            PI = 3;
            message = 6;
            return -1;
        }
    }

    void print_end_of_job(int msg)
    {
        output.open("output.txt", ios::app);
        if (!output)
            return;

        if (msg == 0)
        {
            output << "\nJob Terminated Normally.\n";
            output << "No errors\n\n\n";
        }
        else
        {
            output << "\nJob Terminated Abnormally.\n";

            switch (msg)
            {
            case 1:
                output << "Out of Data\n\n\n";
                break;
            case 2:
                output << "Line Limit Exceeded\n\n\n";
                break;
            case 3:
                output << "Time Limit Exceeded\n\n\n";
                break;
            case 4:
                output << "Operation Code Error\n\n\n";
                break;
            case 5:
                output << "Operand Error\n\n\n";
                break;
            case 6:
                output << "Invalid Page Fault\n\n\n";
                break;
            case 7:
                output << "Time Limit Exceeded and Operation Code Error\n\n\n";
                break;
            case 8:
                output << "Time Limit Exceeded and Operand Error\n\n\n";
                break;
            case 9:
                output << "Time Limit Exceeded and Invalid Page Fault\n\n\n";
                break;
            default:
                output << "Unknown Error\n\n\n";
                break;
            }
        }

        output.close();
    }

    void INIT()
    {
        for (int i = 0; i < 300; i++)
        {
            for (int j = 0; j < 4; j++)
            {
                M[i][j] = ' ';
            }
        }

        for (int i = 0; i < 4; i++)
        {
            IR[i] = ' ';
            R[i] = ' ';
        }

        IC = 0;
        System_interrupt = 0;
        C = false;
        currentLine = 0;

        info.TTL = 0;
        info.TLL = 0;

        TTL = 0;
        TLL = 0;

        TTC = 0;
        LLC = 0;
        PI = 0;
        TI = 0;
        message = -1;

        for (int i = 0; i < 30; i++)
        {
            used[i] = false;
            key[i] = 0;
            value[i] = 0;
        }

        Program_card_couter = 0;
        key_index = -1;
        count = 0;
        gen_address = 0;
        flag = 0;
        PTR = 0;
        SI = 0;
        terminated = false;
        info.JID[0] = '\0';
    }

    void START_EXECUTION()
    {
        IC = 0;
        EXECUTE_USER_PROGRAM();
    }

    void EXECUTE_USER_PROGRAM()
    {
        while (1)
        {
            int addr = Address_Map(IC);

            for (int i = 0; i < 4; i++)
            {
                IR[i] = M[addr][i];
            }

            IC++;
            simulation();

            bool opcodeValid = ((IR[0] == 'G' && IR[1] == 'D') ||
                                (IR[0] == 'P' && IR[1] == 'D') ||
                                (IR[0] == 'H' && IR[1] == ' ') ||
                                (IR[0] == 'L' && IR[1] == 'R') ||
                                (IR[0] == 'S' && IR[1] == 'R') ||
                                (IR[0] == 'C' && IR[1] == 'R') ||
                                (IR[0] == 'B' && IR[1] == 'T'));

            if (!opcodeValid)
            {
                PI = 1;
            }

            if (opcodeValid)
            {
                if ((IR[0] == 'G' && IR[1] == 'D') ||
                    (IR[0] == 'P' && IR[1] == 'D') ||
                    (IR[0] == 'L' && IR[1] == 'R') ||
                    (IR[0] == 'S' && IR[1] == 'R') ||
                    (IR[0] == 'C' && IR[1] == 'R'))
                {
                    gen_address = mapAddress((IR[2] - '0') * 10 + (IR[3] - '0'));
                }
            }

            if (TI == 2)
            {
                if (PI == 1)
                {
                    message = 7;
                    break;
                }
                else if (PI == 2)
                {
                    message = 8;
                    break;
                }
                else if (PI == 3)
                {
                    message = 9;
                    break;
                }
                else if (IR[0] == 'P' && IR[1] == 'D')
                {
                    PD();
                    LLC++;
                    message = 3;
                    break;
                }
                else
                {
                    message = 3;
                    break;
                }
            }
            else if (TI == 0)
            {
                if (PI == 1)
                {
                    message = 4;
                    break;
                }
                else if (PI == 2)
                {
                    message = 5;
                    break;
                }
                else if (PI == 3)
                {
                    message = 6;
                    break;
                }
            }

            if (IR[0] == 'G' && IR[1] == 'D')
            {
                System_interrupt = 1;
                GD();
                if (message == 1)
                    break;
            }
            else if (IR[0] == 'P' && IR[1] == 'D')
            {
                System_interrupt = 2;
                PD();
                LLC++;
                if (LLC > TLL)
                {
                    message = 2;
                    break;
                }
            }
            else if (IR[0] == 'H' && IR[1] == ' ')
            {
                System_interrupt = 3;
                H();
                message = 0;
                break;
            }
            else if (IR[0] == 'L' && IR[1] == 'R')
            {
                LR();
            }
            else if (IR[0] == 'S' && IR[1] == 'R')
            {
                SR();
            }
            else if (IR[0] == 'B' && IR[1] == 'T')
            {
                BT();
            }
            else if (IR[0] == 'C' && IR[1] == 'R')
            {
                CR();
            }
        }
    }

    void simulation()
    {
        TTC++;
        if (TTC > TTL)
        {
            TI = 2;
            message = 3;
        }
    }

    void GD()
    {
        int row = mapAddress((IR[2] - '0') * 10 + (IR[3] - '0'));
        if (row == -1)
        {
            return;
        }

        int col = 0;

        ifstream fp("input.txt");
        if (!fp)
        {
            message = 1;
            return;
        }

        fp.seekg(currentLine, ios::beg);

        if (!fp.getline(str, 100))
        {
            message = 1;
            fp.close();
            return;
        }

        if (str[0] == '$' && str[1] == 'E' && str[2] == 'N' && str[3] == 'D')
        {
            message = 1;
            fp.close();
            return;
        }

        for (int i = 0; i < (int)strlen(str); i++)
        {
            M[row][col] = str[i];
            col++;
            if (col == 4)
            {
                row++;
                col = 0;
            }
        }

        currentLine = (int)fp.tellg();
        fp.close();
    }

    void PD()
    {
        output.open("output.txt", ios::app);
        if (!output)
            return;

        if (flag == 0)
            flag++;
        else
            output << "\n";

        int row = mapAddress((IR[2] - '0') * 10 + (IR[3] - '0'));
        if (row == -1)
        {
            output.close();
            return;
        }

        for (int i = row; i < row + 10; i++)
        {
            for (int j = 0; j < 4; j++)
            {
                output.put(M[i][j]);
            }
        }
        output << "\n";

        output.close();
    }

    void H()
    {
    }

    void LR()
    {
        int row = mapAddress((IR[2] - '0') * 10 + (IR[3] - '0'));
        if (row == -1)
        {
            return;
        }

        for (int i = 0; i < 4; i++)
        {
            R[i] = M[row][i];
        }
    }

    void SR()
    {
        int row = mapAddress((IR[2] - '0') * 10 + (IR[3] - '0'));
        if (row == -1)
        {
            return;
        }

        for (int i = 0; i < 4; i++)
        {
            M[row][i] = R[i];
        }
    }

    void CR()
    {
        int row = mapAddress((IR[2] - '0') * 10 + (IR[3] - '0'));
        if (row == -1)
        {
            return;
        }

        for (int i = 0; i < 4; i++)
        {
            if (R[i] != M[row][i])
            {
                C = false;
                break;
            }
            else
            {
                C = true;
            }
        }
    }

    void BT()
    {
        if (C == true)
        {
            IC = (IR[2] - '0') * 10 + (IR[3] - '0');
            C = false;
        }
    }

    void Load()
    {
        int i = 0;

        input.open("input.txt", ios::in);
        if (!input)
        {
            cout << "File not found";
            exit(1);
        }

        while (input.getline(str, 100))
        {
            if (str[0] == '$' && str[1] == 'A' && str[2] == 'M' && str[3] == 'J')
            {
                PTR = Allocate() * 10;

                info.JID[0] = str[4];
                info.JID[1] = str[5];
                info.JID[2] = str[6];
                info.JID[3] = str[7];
                info.JID[4] = '\0';

                info.TTL = (str[8] - '0') * 1000 + (str[9] - '0') * 100 + (str[10] - '0') * 10 + (str[11] - '0');
                info.TLL = (str[12] - '0') * 1000 + (str[13] - '0') * 100 + (str[14] - '0') * 10 + (str[15] - '0');

                TTL = info.TTL;
                TLL = info.TLL;

                for (int i = PTR; i < PTR + 10; i++)
                {
                    M[i][0] = '0';
                    M[i][2] = '*';
                    M[i][3] = '*';
                }

                cout << "\n---------------------------------------------\n";
                cout << "Job Loaded\n";
                cout << "JID: " << info.JID << "\n";
                cout << "TTL: " << info.TTL << "\n";
                cout << "TLL: " << info.TLL << "\n";
                cout << "PTR: " << PTR << "\n";
                cout << "Press ENTER to execute this job...\n";
                cin.get();

                int col = 0;
                int temp, temp1;

                while (1)
                {
                    if (!input.getline(str, 100))
                        break;

                    if (str[0] == '$' && str[1] == 'D' && str[2] == 'T' && str[3] == 'A')
                    {
                        currentLine = (int)input.tellg();
                        break;
                    }

                    temp = Allocate();
                    temp1 = temp * 10;

                    M[PTR + Program_card_couter][0] = '1';
                    M[PTR + Program_card_couter][3] = temp % 10 + '0';
                    M[PTR + Program_card_couter][2] = temp / 10 + '0';
                    Program_card_couter++;

                    col = 0;
                    for (int i = 0; i < (int)strlen(str); i++)
                    {
                        if (str[i] == ' ')
                            break;
                        M[temp1][col] = str[i];
                        col++;
                        if (col == 4)
                        {
                            temp1++;
                            col = 0;
                        }
                    }
                }

                START_EXECUTION();
            }

            if (str[0] == '$' && str[1] == 'D' && str[2] == 'T' && str[3] == 'A')
            {
                START_EXECUTION();
            }

            if (str[0] == '$' && str[1] == 'E' && str[2] == 'N' && str[3] == 'D')
            {
                i++;

                print_status();
                print_memory_block();

                print_end_of_job(message);

                cout << "\nPress ENTER to load next job...\n";
                cin.get();

                INIT();
            }
        }

        input.close();
    }
};

int main()
{
    ofstream clearFile("output.txt", ios::trunc);
    clearFile.close();

    OS os;
    os.Load();
    return 0;
}