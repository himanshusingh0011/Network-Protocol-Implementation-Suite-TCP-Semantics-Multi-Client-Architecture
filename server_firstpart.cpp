#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include "socks.hpp"
#include <vector>
#include <unistd.h>
using namespace std;

int main(){
    //1
    int ssocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    int port = 5069;
    sockss l = sockss::an(port);
    bind(ssocket, l.tp(), l.sz());
    listen(ssocket, 1);

    cout << "server is on" << endl;
    sockaddr_in cli{};
    socklen_t cen = sizeof(cli);

    int cc = accept(ssocket, (sockaddr*)& cli,&cen);

    cout << "serber is now connected to client" << endl;
    vector<char> b(4096);
    vector<char> msg;
    while(true){
        int n = recv(cc, b.data(), b.size(),0);
        if(n <= 0){
            break;
        }
        msg.insert(msg.end(), b.begin(), b.begin()+n);

        bool whatsgoingon = false;
        for(int i = 0 ; i< n;i++){
            if(b[i] == '\n'){
                whatsgoingon = true;
                break;
            }
        }
        if(whatsgoingon == true){
            break;
        }
    }
    cout << "server got : " << string(msg.begin(), msg.end()-1) << endl;
    int ff;
    ff =0;
    while(ff < msg.size()){
        int k = send(cc, msg.data() + ff , msg.size() - ff, 0);
        ff += k;
        if(k <= 0){
            close(cc);
            close(ssocket);
            return 0;
        }
    }
    close(cc);
    close(ssocket);

    return 0;
}