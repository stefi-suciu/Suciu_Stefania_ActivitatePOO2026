#include <iostream>
#include <string>
#include <cstring>
#include <fstream>
using namespace std;

class Curs{
private:
    const int id;
    static int contor;
    string denumire;
    float pret;
    int nrModule;
    string* module;
public:
    Curs():id(contor++){
        this->denumire = "POO";
        this->pret = 100;
        this->nrModule = 2;
        this->module = new string[this->nrModule];
        this->module[0] = "Clase";
        this->module[1] = "Mostenire";
    }
    Curs(string denumire, float pret, int nrModule, string* module):id(contor++){
        this->denumire = denumire;
        this->pret = pret;
        this->nrModule = nrModule;
        this->module = new string[nrModule];
        for (int i=0; i<nrModule; i++){
            this->module[i] = module[i];
        }
    }
    Curs(const Curs& c):id(contor++){
        this->denumire = c.denumire;
        this->pret = c.pret;
        this->nrModule = c.nrModule;
        this->module = new string[c.nrModule];
        for (int i=0; i<c.nrModule; i++){
            this->module[i] = c.module[i];
        }
    }
    ~Curs(){
        delete[] this->module;
    }
    Curs& operator=(const Curs& c){
        if (this != &c){
            this->denumire = c.denumire;
            this->pret = c.pret;
            this->nrModule = c.nrModule;
            delete[] this->module;
            this->module = new string[c.nrModule];
            for (int i=0; i<c.nrModule; i++){
                this->module[i] = c.module[i];
            }
        }
        return* this;
    }
    float getPret(){
        return this->pret;
    }
    void setPret(float pret){
        if(pret > 0){
            this->pret = pret;
        }
        else{
            this->pret = 100;
        }
    }
    friend ostream& operator<<(ostream& out, const Curs& c){
        out << "ID: " << c.id << endl;
        out << "Denumire: " << c.denumire << endl;
        out << "Pret: " << c.pret << endl;
        out << "Nr. module: " << c.nrModule << endl;
        out << "Module: " << endl;
        for (int i=0; i<c.nrModule; i++){
            out << c.module[i] << endl;
        }
        return out;
    }
    friend istream& operator>>(istream& in, Curs& c){
        in >> c.denumire;
        in >> c.pret;
        in >> c.nrModule;
        delete[] c.module;
        c.module = new string[c.nrModule];
        for (int i=0; i<c.nrModule; i++){
            in >> c.module[i];
        }
        return in;
    }
    Curs operator+(float suma){
        Curs copie(*this);
        copie.pret += suma;
        return copie;
    }
    Curs& operator+=(string modul){
        string* aux = new string[this->nrModule + 1];
        for (int i=0; i<this->nrModule; i++){
            aux[i] = this->module[i];
        }
        aux[this->nrModule] = modul;
        delete[] this->module;
        this->module = aux;
        this->nrModule++;
        return* this;
    }
    Curs& operator-=(float reducere){
        this->pret -= reducere;
        if (this->pret < 0){
            this->pret = 0;
        }
        return* this;
    }
    bool operator==(const Curs& c){
        if (this->denumire == c.denumire && this->pret == c.pret){
            return true;
        }
        else{
            return false;
        }
    }
    bool operator>(const Curs& c){
        if (this->pret > c.pret){
            return true;
        }
        else{
            return false;
        }
    }
    string operator[](int pozitie){
        if (pozitie >=0 && pozitie < this->nrModule){
            return this->module[pozitie];
        }
        else{
            return "";
        }
    }
    Curs& operator++(){
        this->pret += 1;
        return* this;
    }
    Curs operator++(int){
        Curs copie(*this);
        this->pret += 1;
        return copie;
    }
    float operator()(){
        if (this->nrModule > 0){
            return this->pret / this->nrModule;
        }
        else{
            return 0;
        }
    }
    explicit operator int(){
        return this->nrModule;
    }
    friend ofstream& operator<<(ofstream& out, const Curs& c){
        out << c.denumire << endl << c.pret << endl << c.nrModule << endl;
        for (int i=0; i<c.nrModule; i++){
            out << c.module[i] << endl;
        }
        return out;
    }
    friend ifstream& operator>>(ifstream& in, Curs& c){
        in >> c.denumire;
        in >> c.pret;
        in >> c.nrModule;
        delete[] c.module;
        c.module = new string[c.nrModule];
        for (int i=0; i<c.nrModule; i++){
            in >> c.module[i];
        }
        return in;
    }
};
int Curs::contor=1;

class CursPremium : public Curs{
private:
    float taxaCertificat;
public:
    CursPremium() : Curs(){
        this->taxaCertificat = 100;
    }
    CursPremium(string denumire, float pret, int nrModule, string* module, float taxaCert) : Curs(denumire, pret, nrModule, module){
        this->taxaCertificat = taxaCert;
    }
    CursPremium(const CursPremium& cp):Curs(cp){
        this->taxaCertificat = cp.taxaCertificat;
    }
    CursPremium& operator=(const CursPremium& cp){
        if (this != &cp){
            Curs::operator=(cp);
            this->taxaCertificat = cp.taxaCertificat;
        }
        return* this;
    }
    friend ostream& operator<<(ostream& out, const CursPremium& cp){
        out << (const Curs&)cp;
        out << "Taxa certificat: " << cp.taxaCertificat << endl;
        return out;
    }
    friend istream& operator>>(istream& in, CursPremium& cp){
        in >> (Curs&)cp;
        in >> cp.taxaCertificat;
        return in;
    }
};
int main(){
    Curs c1;
    cout << c1 << endl;
    string moduleMicro[] = {"Preturi", "Bunuri"};
    Curs c2("Micro", 200, 2, moduleMicro);
    cout << c2 << endl;
    Curs c3(c2);
    cout << c3 << endl;
    Curs c4;
    c4=c1;
    cout << c4 << endl;
    //operator +
    c4 = c1 + 100;
    cout << c4 << endl;
    c1 += "Mostenire";
    cout << c1 << endl;

    cout << (c1==c2) << endl;
    cout << (c1>c2) << endl;
    cout << c2[0] << endl;
    
    cout << c1() << endl;
    cout << (int)c3 << endl;

    ofstream f1("curs.txt");
    f1 << c2;
    f1.close();

    Curs c5;
    ifstream f2("curs.txt");
    f2 >> c5;
    f2.close();
    cout << c5 << endl;
    return 0;
    
}