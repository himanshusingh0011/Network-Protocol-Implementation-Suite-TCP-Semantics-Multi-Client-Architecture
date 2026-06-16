#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include "socks.hpp"

using namespace std;

static void func1(int fd, const string& s){
    int off = 0;
    string out = s; out.push_back('\n');
    while (off < (int)out.size()){
        int i = send(fd, out.data() + off, (int)out.size() - off, 0);
        if (i <= 0) break;
        off += i;
    }
}

int main(int argc, char** argv){
    char h[] = "127.0.0.1";
    int port = 5069;
    string ID = argv[1];
    cout << "Client " << ID << " starting" << endl;
    int s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockss sv = sockss::fr(h, port);
    cout << "Client " << ID << " connected to server" << endl;

    func1(s, "ID " + ID);

    thread rx([&](){
        string s1;
        vector<char> b(4096);
        while (true){
            int n = recv(s, b.data(), (int)b.size(), 0);
            if (n <= 0) break;
            for (int i = 0; i < n; ++i){
                if (b[i] == '\n'){
                    if (s1.rfind("FROM ", 0) == 0){
                        size_t sp = s1.find(' ', 5);
                        string from = (sp==string::npos)? "" : s1.substr(5, sp-5);
                        string body = (sp==string::npos)? "" : s1.substr(sp+1);
                        cout << "\n Message received at client " << ID
                             << " from client " << from << " : " << body << endl;
                    }
                    s1.clear();
                    cout << "Target client number: ";
                    cout.flush();
                } else s1.push_back(b[i]);
            }
        }
    });
    rx.detach();

    while (true){
        string tar, msg;
        cout << "target client number: ";
        if (!getline(cin, tar)) break;
        if (tar.empty()) break;   
        cout << "Message: ";
        if (!getline(cin, msg)){
            break;
        }
        if (msg.empty()){
            continue;
        }

        func1(s, tar + " " + msg);   
    }

    close(s);
    return 0;
}