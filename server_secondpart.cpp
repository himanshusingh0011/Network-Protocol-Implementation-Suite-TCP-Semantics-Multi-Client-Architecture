#include <iostream>
#include <vector>
#include "socks.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <semaphore.h>
#include <thread>

using namespace std;

sem_t cls_sem; 
vector<int> cls;   
void chat(int ff){
    vector<char> b(4096);
    bool huh_live = true;
    while(huh_live){
        vector<char> msg;
        bool gtnl = false;
        bool newbol = true;
        while (!gtnl && newbol){
            int n = recv(ff, b.data(), (int)b.size(), 0);
            if(n <= 0){
                newbol  = false;
                huh_live = false;
                break;
            }
            else {
                msg.insert(msg.end(), b.begin(), b.begin() + n);
                for (int i = 0; i < n; ++i){
                    if (b[i] == '\n'){     
                        gtnl = true;  
                        break;
                    }
                }
            }
        }
        if(!huh_live){
            break;
        }
        cout << "server got : " << string(msg.begin(), msg.end() - 1) << endl;
        sem_wait(&cls_sem);
        for (int s : cls){
            int fe = 0;
            while(fe < msg.size()) {
                int k = send(s, msg.data() + fe, (int)msg.size() - fe, 0);
                if (k <= 0){
                    break;
                }
                fe += k;
            }
        }
        sem_post(&cls_sem);
    }

    sem_wait(&cls_sem);
    for (size_t i = 0; i < cls.size(); ++i){
        if (cls[i] == ff){
            cls[i] = cls.back();
            cls.pop_back();
            break;
        }
    }
    sem_post(&cls_sem);
    close(ff);
}

int main(){
    int ssocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    int port = 5069;
    sockss l = sockss::an(port);
    bind(ssocket, l.tp(), l.sz());
    listen(ssocket, 4);
    sem_init(&cls_sem, 0, 1);
    cout << "server is on" << endl;

    while (true) {
        sockaddr_in cli{};
        socklen_t cen = sizeof(cli);
        int cc = accept(ssocket, (sockaddr*)&cli, &cen);
        sem_wait(&cls_sem);
        cls.push_back(cc);
        cout << "connected clients: " << cls.size() << endl;
        sem_post(&cls_sem);
        thread(chat, cc).detach();
    }
    return 0;
}
