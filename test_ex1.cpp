#include <iostream>
#include <cstring>
#include <string>
#include <fstream>
using namespace std;

class Film{
private:
    const int id;
    static int contor;
    char* titlu;
    float pretBilet;
    int nrActori;
    string* actori;
public:
    Film():id(contor++){
        this->titlu = new char[strlen("Inception")+1];
        strcpy(this->titlu, "Inception");
        this->pretBilet = 0;
        this->nrActori = 2;
        this->actori = new string[this->nrActori];
        this->actori[0] = "John";
        this->actori[1] = "Brad";
    }
    Film(const char* titlu, float pretBilet, int nrActori, string* actori):id(contor++){
        this->titlu = new char[strlen(titlu)+1];
        strcpy(this->titlu, titlu);
        this->pretBilet = pretBilet;
        this->nrActori = nrActori;
        this->actori = new string[nrActori];
        for (int i=0; i<nrActori; i++){
            this->actori[i] = actori[i];
        }
    }
    ~Film(){
        delete[] this->actori;
        delete[] this->titlu;
    }
    Film(const Film& f):id(contor++){
        this->titlu= new char[strlen(f.titlu)+1];
        strcpy(this->titlu, f.titlu);
        this->pretBilet = f.pretBilet;
        this->nrActori = f.nrActori;
        this->actori = new string[nrActori];
        for (int i=0; i<nrActori; i++){
            this->actori[i] = f.actori[i];
        }
    }
    Film& operator=(const Film& f){
        if (this != &f){
            delete[] this->titlu;
            delete[] this->actori;
            this->titlu= new char[strlen(f.titlu)+1];
            strcpy(this->titlu, f.titlu);
            this->pretBilet = f.pretBilet;
            this->nrActori = f.nrActori;
            this->actori = new string[nrActori];
            for (int i=0; i<nrActori; i++){
                this->actori[i] = f.actori[i];
            }
        }
        return* this;
    }
    float getPretBilet(){
        return this->pretBilet;
    }
    void setPretBilet(float pretBiletNou){
        this->pretBilet = pretBiletNou;
    }
    friend ostream& operator<<(ostream& out, const Film& f){
        out << "Titlu film: " << f.titlu << endl;
        out << "Pret bilet: " << f.pretBilet << endl;
        out << "Numar actori: " << f.nrActori << endl;
        out << "Actori: " << endl;
        for (int i=0; i<f.nrActori; i++){
            out << f.actori[i] << endl;
        }
        return out;
    }
    friend istream& operator>>(istream& in, Film& f){
        delete[] f.titlu;
        char buffer[100];
        in >> buffer;
        f.titlu = new char[strlen(buffer)+1];
        strcpy(f.titlu, buffer);
        in >> f.pretBilet;
        in >> f.nrActori;
        delete[] f.actori;
        f.actori = new string[f.nrActori];
        for (int i=0; i<f.nrActori; i++){
            in >> f.actori[i];
        }
        return in;
    }
    Film operator+(float suma){
        Film copie(*this);
        copie.pretBilet += suma;
        return copie;
    }
    string operator[](int pozitie){
        if (pozitie >= 0 && pozitie < this->nrActori){
            return this->actori[pozitie];
        }
        else{
            return "Pozitie invalida";
        }
    }
    Film operator++(int){
        Film copie(*this);
        this->pretBilet += 1;
        return copie;
    }
    friend ofstream& operator<<(ofstream& out, const Film& f){
        out << f.titlu << endl;
        out << f.pretBilet << endl;
        out << f.nrActori << endl;
        for (int i=0; i<f.nrActori; i++){
            out << f.actori[i] << endl;
        }
        return out;
    }
    friend ifstream& operator>>(ifstream& in, Film& f){
        delete[] f.titlu;
        char buffer[100];
        in >> buffer;
        f.titlu = new char[strlen(buffer)+1];
        strcpy(f.titlu, buffer);
        in >> f.pretBilet;
        in >> f.nrActori;
        delete[] f.actori;
        f.actori = new string[f.nrActori];
        for (int i=0; i<f.nrActori; i++){
            in >> f.actori[i];
        }
        return in;
    }
    void scriereInFisierBinar(fstream& f){
        int lungime = strlen(this->titlu);
        f.write((char*)&lungime, sizeof(lungime));
        f.write(this->titlu, lungime);

        f.write((char*)&this->pretBilet, sizeof(this->pretBilet));
        f.write((char*)&this->nrActori, sizeof(this->nrActori));

        for(int i=0; i<this->nrActori; i++){
            int lungimeActori = this->actori[i].length();
            f.write((char*)&lungimeActori, sizeof(lungimeActori));
            f.write(this->actori[i].c_str(), lungimeActori);
        }
    }
    void citireDinFisierBinar(fstream& f){
        int lungime;
        f.read((char*)&lungime, sizeof(lungime));
        
        delete[] this->titlu;
        this->titlu = new char[lungime+1];
        f.read(this->titlu, lungime);
        this->titlu[lungime] = '\0';

        f.read((char*)&this->pretBilet, sizeof(this->pretBilet));
        f.read((char*)&this->nrActori, sizeof(this->nrActori));

        delete[] this->actori;
        this->actori = new string[this->nrActori];
        for (int i=0; i<this->nrActori; i++){
            int lungimeActori;
            f.read((char*)&lungimeActori, sizeof(lungimeActori));

            char* aux = new char[lungimeActori+1];
            f.read(aux, lungimeActori);
            aux[lungimeActori] = '\0';

            this->actori[i] = aux;
            delete[] aux;
        }
        

    }
};
class Film3D : public Film{
private: 
    float taxa3D;
public:
    Film3D() : Film(){
        this->taxa3D = 10;
    }
    Film3D(const char* titlu, float pretBilet, int nrActori, string* actori, float taxa3D) : Film(titlu, pretBilet, nrActori, actori){
        this->taxa3D = taxa3D;
    }
    Film3D(const Film3D& fd) : Film(fd){
        this->taxa3D = fd.taxa3D;
    }
    Film3D& operator=(const Film3D& fd){
        if (this != &fd){
            Film::operator=(fd);
            this->taxa3D = fd.taxa3D;
        }
        return* this;
    }
    friend ostream& operator<<(ostream& out, const Film3D& fd){
        out << (const Film&)fd;
        out << fd.taxa3D;
        return out;
    }
    
};
int Film::contor=100;

int main(){
    Film f1;

    ofstream fout("film.txt");
    fout << f1;
    fout.close();
    
    ifstream fin("film.txt");
    fin >> f1;
    fin.close();
    cout << f1 << endl;

    string actori[] = {"Mark", "Nicholas"};
    Film f2("Prestige", 50, 2, actori);
    
    ofstream fout2("film2.txt");
    fout2 << f2;
    fout2.close();

    ifstream fin2("film2.txt");
    fin2 >> f2;
    fin2.close();
    cout << f2 << endl;

    fstream fb1("film.bin", ios::binary | ios::out);
    f1.scriereInFisierBinar(fb1);
    fb1.close();

    fstream fb2("film.bin", ios::binary | ios::in);
    f1.scriereInFisierBinar(fb2);
    fb2.close();
    return 0;
}