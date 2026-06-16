#include <iostream>
#include <vector>
#include <unordered_map>
#include "socks.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <semaphore.h>
#include <thread>

using namespace std;

sem_t sm_ll;
vector<int> cln;
unordered_map<int,int> fidx;
unordered_map<int,int> idxf;

static void sl(int fd, const string& s){
    string out = s; out.push_back('\n');
    int off = 0;
    while (off < (int)out.size()){
        int k = send(fd, out.data() + off, (int)out.size() - off, 0);
        if (k <= 0) break;
        off += k;
    }
}

static void hhzzz(int fd){
    vector<char> b(4096);
    string ggs;
    while (true){
        int n = recv(fd, b.data(), (int)b.size(), 0);
        if (n <= 0) break;
        for (int i = 0; i < n; ++i){
            if (b[i] == '\n'){
                if (!ggs.empty()){
                    if (ggs.size() >= 3 && ggs[0]=='I' && ggs[1]=='D' && ggs[2]==' '){
                        int myId = 0;
                        bool ok = false;
                        int j = 3;
                        while (j < ggs.size() && ggs[j] >= '0' && ggs[j] <= '9'){ ok = true; myId = myId*10 + (ggs[j]-'0'); ++j; }
                        if (ok){
                            sem_wait(&sm_ll);
                            if (fidx.count(fd)) idxf.erase(fidx[fd]);
                            fidx[fd] = myId;
                            idxf[myId] = fd;
                            sem_post(&sm_ll);
                        }
                    } else {
                        int ti = 0;
                        bool ok = false;
                        size_t j = 0;
                        while (j < ggs.size() && ggs[j] >= '0' && ggs[j] <= '9'){ ok = true; ti = ti*10 + (ggs[j]-'0'); ++j; }
                        if (ok && j < ggs.size() && ggs[j] == ' '){
                            string body = ggs.substr(j + 1);
                            int senderId = -1, tfd = -1;
                            sem_wait(&sm_ll);
                            auto itS = fidx.find(fd); if (itS != fidx.end()) senderId = itS->second;
                            auto itT = idxf.find(ti); if (itT != idxf.end()) tfd = itT->second;
                            sem_post(&sm_ll);
                            if (senderId >= 0 && tfd >= 0) sl(tfd, "FROM " + to_string(senderId) + " " + body);
                        }
                    }
                }
                ggs.clear();
            } else {
                ggs.push_back(b[i]);
            }
        }
    }
    int who = -1;
    sem_wait(&sm_ll);
    for (size_t i = 0; i < cln.size(); ++i){ if (cln[i] == fd){ cln[i] = cln.back(); cln.pop_back(); break; } }
    auto it = fidx.find(fd);
    if (it != fidx.end()){ who = it->second; idxf.erase(it->second); fidx.erase(it); }
    sem_post(&sm_ll);
    close(fd);
}

int main(){
    int s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    int yes = 1; setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
    int port = 5069;
    sockss l = sockss::an(port);
    bind(s, l.tp(), l.sz());
    listen(s, 16);
    sem_init(&sm_ll, 0, 1);
    cout << "server is on" << endl;
    while (true){
        sockaddr_in cli{}; socklen_t len = sizeof(cli);
        int fd = accept(s, (sockaddr*)&cli, &len);
        if (fd < 0) continue;
        sem_wait(&sm_ll);
        cln.push_back(fd);
        size_t n = cln.size();
        sem_post(&sm_ll);
        cout << "client connected : " << n << endl;
        thread(hhzzz, fd).detach();
    }
}
