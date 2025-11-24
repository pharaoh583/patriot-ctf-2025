#include<iostream>
#define forn(i, n) for(int i = 0; i < int(n); i++)
using namespace std;

#define FLAG_LEN 30
uint8_t TARGET[FLAG_LEN] = {
    0x5A,0x3D,0x5B,0x9C,0x98,0x73,0xAE,0x32,0x25,0x47,0x48,0x51,0x6C,0x71,0x3A,0x62,0xB8,0x7B,0x63,0x57,0x25,0x89,0x58,0xBF,0x78,0x34,0x98,0x71,0x68,0x59
};

const uint8_t XOR_KEY[5] = {0x42, 0x73, 0x21, 0x69, 0x37};
const uint8_t MAGIC_ADD = 0x2A;

void printFlag() {
    forn(i, FLAG_LEN) {
        cout<<TARGET[i];
    } cout<<endl;
}

int main() {
    //first reverse XOR with positiion
    cout<<"[1/4] Reverse Applying coordinate calibration..."<<endl;
    forn(i, FLAG_LEN) {
        TARGET[i] ^= i;
    }
    printFlag();

    //second substract modulo 256
    cout<<"[2/4] Reverse applying gravitational shift..."<<endl;
    forn(i, FLAG_LEN) {
        TARGET[i] = (TARGET[i] - MAGIC_ADD + 256)%256;
    }
    printFlag();

    //third reverse swapped positions
    cout<<"[3/4] Reverse applying spatial transposition..."<<endl;
    for(int i = 0; i < FLAG_LEN; i += 2) {
        swap(TARGET[i], TARGET[i + 1]);
    }
    printFlag();

    //finally reverse XORing key
    cout<<"[4/4] Reverse applying quantum entanglement cipher..."<<endl;
    forn(i, FLAG_LEN) {
        TARGET[i] ^= XOR_KEY[i%5];
    }
    printFlag();
}