#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <thread>
#include <mutex>
#include <vector>
#include <chrono>//
#include <atomic>//

using namespace std;
namespace fs = filesystem;
mutex outputMutex;

atomic<int> filesScanned(0);
atomic<int> matchesFound(0);

void searchFile(const string& filename, const string& keyword){
    ifstream file(filename);

    if(!file.is_open())
        return;

    filesScanned++;
    string line;
    int lineNumber = 1;

    while(getline(file,line))
    {
        if(line.find(keyword) != string::npos)
        {
            matchesFound++;
            lock_guard<mutex> lock(outputMutex);

            cout<< filename
                << " : Line "
                << lineNumber
                << " : "
                << line
                << endl;

        }

        lineNumber++;
    }

    file.close();
}

int main(int argc, char* argv[]){
    auto start = chrono::high_resolution_clock::now();
    if(argc != 3)
    {
        cout << "Usage: "
            << argv[0]
            << " <directory> <keyword>"
            << endl;

        return 1;
    }

    string directory = argv[1];
    string keyword = argv[2];

    if(!fs::exists(directory)){
        cout << "Error: Directory does not exist."
            << endl;
        return 1;
    }

    if(!fs::is_directory(directory))
    {
        cout << "Error: Path is not a directory."
             << endl;
        return 1;
    }

    if(keyword.empty())
    {
        cout << "Error: Keyword cannot be empty."
             << endl;
        return 1;
    }

    vector<thread> threads;

    try{
        for(const auto& entry :
            fs::recursive_directory_iterator(directory))
        {
            if(entry.is_regular_file())
            {
                threads.emplace_back(searchFile,entry.path().string(),keyword);
            }
        }
    }
    catch(const exception& e){
        cout << "Filesystem Error: "
            << e.what()
            << endl;
        return 1;
    }

    for(auto& t : threads){
        t.join();
    }

    auto end =chrono::high_resolution_clock::now();
    auto duration=chrono::duration_cast<chrono::milliseconds>(end - start);
    
    cout << "\nFiles Scanned: "
        << filesScanned << endl;

    cout << "Matches Found: "
        << matchesFound << endl;

    cout << "Time Taken: "
        << duration.count()
        << " ms" << endl;

    return 0;
}