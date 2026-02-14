#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <getopt.h>
using namespace std;

class Params
{
private:
string pathName = ".";
string outputFileName;
ofstream output;
bool verbose = false; 
int fileSize = 1;
string commandLineTyped;


public:
Params(int argCount, char* argVector[]);
void usage();
void print();
};


