#include <iostream>
#include <vector>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <thread>
#include "socks.hpp"
using namespace std;

int main(){
    int port = 5069;
    bool rn = true;
    char h[] = "127.0.0.1";
    int ssocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    cout << "client is starting" << endl;

    sockss srvr = sockss::fr(h, port);
    connect(ssocket, srvr.tp(), srvr.sz());

    thread rrx([&](){
        vector<char> b(4096);
        vector<char> message_got_back;
        while(true){
            int n = recv(ssocket, b.data(), b.size(), 0);
            if(n <= 0){
                break;
            }
            else{
                for(int i = 0; i < n; ++i){
                    if(b[i] == '\n'){
                        cout << "echo msg : " << string(message_got_back.begin(), message_got_back.end()) << endl;
                        message_got_back.clear();
                    }
                    else{
                        message_got_back.push_back(b[i]);
                    }
                }
        }
        }
    });


    rrx.detach();
    while(rn){
        string msg;
        if(!getline(cin, msg)){
            break;
        }
        msg.push_back('\n');

        int ff = 0;
        while(ff < (int)msg.size()){
            int k = send(ssocket, msg.data() + ff, (int)msg.size() - ff, 0);
            if(k <= 0){ rn = false; break; }
            ff += k;
        }
        if(!rn){
            break;
        }
        cout << "message sent" << endl;
    }
    close(ssocket);
    return 0;
}
