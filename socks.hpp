#include <netinet/in.h>
#include <arpa/inet.h>

class sockss{
public:
    sockaddr_in ad{};
    sockss() : ad{}{
        ad.sin_family = AF_INET;
    }
    static sockss an(uint16_t port){
        sockss s;
        s.ad.sin_port = htons(port);
        s.ad.sin_addr.s_addr = htonl(INADDR_ANY);
        return s;
    }
    static sockss fr(char* ip, uint16_t port){
        sockss s;
        s.ad.sin_port = htons(port);
        ::inet_pton(AF_INET, ip, &s.ad.sin_addr);
        return s;
    }
    sockaddr* tp(){
        return reinterpret_cast <sockaddr*>(&ad);
    }
    socklen_t sz(){
        return sizeof(ad);
    }
    sockaddr_in& r(){
        return ad;
    }
};