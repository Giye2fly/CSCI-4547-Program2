#include "Params.hpp"

Params::Params(int argCount, char *argVector[])
{   
    //Gets the command line that was typed by the user 
    for(int i = 0; i < argCount; i++){
        commandLineTyped += argVector[i]; 
        commandLineTyped += " ";
    }

    // Short option string: letters followed by ':' require an argument
    const char *optionStr = "m:vis:";

    // Define supported long options for getopt_long()
    const option longOpts[] = {
        {"minsize", required_argument, nullptr, 'm'},
        {"info", no_argument, nullptr, 'i'},
        {"searchsubdir", required_argument, nullptr, 's'},
        {"output", required_argument, nullptr, 1},
        {0, 0, 0, 0}};

    // Pointer to store index of matched long option (not used, but required by getopt_long)
    int *longIndex = nullptr;
    
    // Stores the option character returned by getopt_long()
    int getOptL;
    
    // Parse command-line options using getopt_long() until no options remain
    while ((getOptL = getopt_long(argCount, argVector, optionStr, longOpts, longIndex)) != -1)
    {
        switch (getOptL)
        {
        case 'm':      
          fileSize = stoi(optarg);
          break;
          
        case 'v':
            verbose = true;
            break;

        case 'i':
            usage();
            exit(0);
        
        case 's':
            pathName = optarg;
            break;

        case 1:
            outputFileName = optarg;
            output.open(outputFileName);
            break;

        case '?':
            usage();
            exit(1);
        }
    }
}

//Describes the sweeper command and the options that go along with it
void Params::usage(){
    cout << "Usage: sweeper [options] - used to serarch for duplicate files in your Unix file directory.\n";
    cout << "The following options are available:\n "; 
    cout << "-m, long version: --minsize <size> - used to define the minumim file size you want to search for.\n";
    cout << "-i, long verison: --info - used to provide information how to use the sweeper command.\n";
    cout << "-v, (no long version) - used to print the name of every file and directory.\n";
    cout << "-s, --long version: --searchsubdir<path> - used to a serach in the subdirectory provided.\n";
    cout << "(no short version), --output<filename> - used to write program results to the specified output file.\n";
    cout << "The following are defualt behaviors:\n";
    cout << "minfilesize is automatically set to 1.\n";
    cout << "directory serach starts in the directory you're currently in.\n";
}


void Params::print(){

    //Checks to see if an output file was opened, if not then the content is printed to the terminal
    ostream& out = output.is_open() ? output : cout;
    
    out << "Command: " << commandLineTyped << "\n";
    out << "Start at: " << pathName << "\n";
    out << "Verbose? "; 
    if(verbose == true){
        out << "Yes\n";
    }else{
         out << "No\n";
    };
    out << "Minumium file size: " << fileSize << " byte(s)" << "\n";
}