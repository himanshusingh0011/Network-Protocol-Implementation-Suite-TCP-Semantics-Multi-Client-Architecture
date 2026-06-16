#include <iostream> 
#include <sys/socket.h>
#include <netinet/in.h>
#include "socks.hpp"
#include <vector>
#include <unistd.h>
using namespace std;

int main(){
    int port = 5069;
    char h[] = "127.0.0.1";
    int ssocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    cout << "client is starting" << endl;

    sockss srvr = sockss::fr(h, port);
    connect(ssocket, srvr.tp(),srvr.sz());
    string msg;
    cout << "your message - ";
    getline(cin , msg);
    msg.push_back('\n');

    int ff;
    ff = 0;
    while(ff < msg.size()){
        int k = send(ssocket, msg.data() + ff , msg.size() - ff, 0);
        ff += k;
        if(k <= 0){
            break;
        }
    }
    cout << "message sent" << endl;

    vector<char> b(4096);
    vector<char> message_got_back;
    while(true){
        int n = recv(ssocket, b.data(), b.size(), 0);
        if(n <= 0){
            break;
        }
        message_got_back.insert(message_got_back.end(), b.begin(), b.begin()+n);
        bool whatsup = false;
        for(int i = 0;i<n; i++){
            if(b[i] == '\n'){
                whatsup = true;
                break;
            }
        }
        if(whatsup == true){
            break;
        }
    }
    cout << "echo msg : " << string(message_got_back.begin() , message_got_back.end()-1) << endl;
    close(ssocket);
    return 0;
}