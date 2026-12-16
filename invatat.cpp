#include <iostream>
#include <string>
#include <cstring>
using namespace std;
//1. Ce este moștenirea?
//Moștenirea ne permite să construim o clasă nouă pornind de la o clasă deja existentă, fără să rescriem toate atributele și metodele.

#pragma region clasa Adresa
class Adresa{
private:
    string oras;
    string strada;
    int numar;
public:
    Adresa(){
        this->oras = "Brasov";
        this->strada = "Republicii";
        this->numar = 10;
    }
    Adresa (string oras, string strada, int numar){
        this->oras = oras;
        this->strada = strada;
        this->numar = numar;
    }
    friend ostream& operator<<(ostream& out, const Adresa& a){
        out << "Oras: " << a.oras << endl;
        out << "Strada: " << a.strada << endl;
        out << "Numar: " << a.numar << endl;
        return out;
    }
    friend istream& operator>>(istream& in, Adresa& a){
        cout << "Oras: ";
        in >> a.oras;
        cout << "Strada: ";
        in >> a.strada;
        cout << "Numar: ";
        in >> a.numar;
        return in;
    }
    string getOras(){
        return this->oras;
    }
};
#pragma endregion

#pragma region clasa Hotel
class Hotel{
private:
    Adresa adresa; //hotel has a adresa 
    const int idHotel;
    static int contor;
    char* denumire;
    string locatie;
    int nrStele;
    bool arePiscina;
    int nrCamere;
    string* tipuriCamere;
    float* preturiCamere;
public:
    //constructor fara parametri
#pragma region constructori hotel
    Hotel():idHotel(contor++){
        this->denumire = new char[strlen("Hotel Central")+1];
        strcpy(this->denumire, "Hotel Central");
        this->locatie = "Brasov";
        this->nrStele = 4;
        this->arePiscina = true;
        this->nrCamere = 3;

        this->tipuriCamere = new string[nrCamere];
        this->tipuriCamere[0] = "Single";
        this->tipuriCamere[1] = "Double";
        this->tipuriCamere[2] = "Apartament";

        this->preturiCamere = new float[nrCamere];
        this->preturiCamere[0] = 200;
        this->preturiCamere[1] = 350;
        this->preturiCamere[2] = 600;
    }
    Hotel(const char* _denumire, string _locatie, int _nrStele, Adresa a):idHotel(contor++){
        this->adresa = a;
        this->denumire = new char[strlen(_denumire)+1];
        strcpy(this->denumire, _denumire);

        this->locatie = _locatie;
        this->nrStele = _nrStele;
        this->arePiscina = false;
        this->nrCamere = 2;

        this->tipuriCamere = new string[nrCamere];
        this->tipuriCamere[0] = "Single";
        this->tipuriCamere[1] = "Double";

        this->preturiCamere = new float[this->nrCamere];
        this->preturiCamere[0] = 100;
        this->preturiCamere[1] = 250;

    }
    ~Hotel(){
        delete[] this->denumire;
        delete[] this->tipuriCamere;
        delete[] this->preturiCamere;
    }
    //constructor de copiere
    Hotel(const Hotel& h):idHotel(contor++){
        this->adresa = h.adresa;

        if (h.denumire != nullptr){
            this->denumire = new char[strlen(h.denumire)+1];
            strcpy(this->denumire, h.denumire);
        }
        else{
            this->denumire = nullptr;
        }
        this->locatie = h.locatie;
        this->nrStele = h.nrStele;
        this->arePiscina = h.arePiscina;
        this->nrCamere = h.nrCamere;

        if (h.nrCamere >= 0 && h.tipuriCamere != nullptr && h.preturiCamere != nullptr){
            this->tipuriCamere = new string[h.nrCamere];
            for (int i=0; i<h.nrCamere; i++){
                this->tipuriCamere[i] = h.tipuriCamere[i];
            }
            this->preturiCamere = new float[h.nrCamere];
            for (int i=0; i<h.nrCamere; i++){
                this->preturiCamere[i] = h.preturiCamere[i];
            }
        }
        else{
            this->nrCamere = 0;
            this->tipuriCamere = nullptr;
            this->preturiCamere = nullptr;
        }
    }
#pragma endregion
    //operator =
#pragma region operator =
    Hotel& operator=(const Hotel& h){
        if (this != &h){
            delete[] this->denumire;
            if (h.denumire != nullptr){
                this->denumire = new char[strlen(h.denumire)+1];
                strcpy(this->denumire, h.denumire);
            }
            else{
                this->denumire = nullptr;
            }
            this->locatie = h.locatie;
            this->nrStele = h.nrStele;
            this->arePiscina = h.arePiscina;

            this->adresa = h.adresa;
            
            
            if (h.nrCamere >= 0 && h.tipuriCamere != nullptr && h.preturiCamere != nullptr){
                this->nrCamere = h.nrCamere;
                delete[] this->tipuriCamere;
                this->tipuriCamere = new string[h.nrCamere];
                for (int i=0; i<h.nrCamere; i++){
                    this->tipuriCamere[i] = h.tipuriCamere[i];
                }
                delete[] this->preturiCamere;
                this->preturiCamere = new float[h.nrCamere];
                for (int i=0; i<h.nrCamere; i++){
                    this->preturiCamere[i] = h.preturiCamere[i];
                }
            }
            else{
                delete[] this->tipuriCamere;
                delete[] this->preturiCamere;

                this->nrCamere = 0;
                this->tipuriCamere = nullptr;
                this->preturiCamere = nullptr;
            }
        }
        return* this;
    }
#pragma endregion

#pragma region operator << 

    //operator <<
    friend ostream& operator<<(ostream& out, const Hotel& h){
        out << "ID hotel: " << h.idHotel << endl;
        out << "Denumire: " << h.denumire << endl;
        out << "Locatie: " << h.locatie << endl;
        out << "Nr. stele: " << h.nrStele << endl;
        out << "Are piscina: " << (h.arePiscina ? "DA" : "NU") << endl;
        out << "Nr. camere: " << h.nrCamere << endl;
        out << "Tipuri camere: " << endl;
        for (int i=0; i<h.nrCamere; i++){
            out << h.tipuriCamere[i] << endl;
        }
        out << "Preturi camere: " << endl;
        for (int i=0; i<h.nrCamere; i++){
            out << h.preturiCamere[i] << endl;
        }
        out << h.adresa;
        return out;
    }
#pragma endregion

#pragma region getteri
    //getteri
    int getIDHotel(){
        return this->idHotel;
    }
    static int getContor(){
        return contor;
    }
    string getDenumire(){
        if (this->denumire != nullptr){
            return this->denumire;
        }
        else{
            return "";
        }
    }
    string getLocatie(){
        return this->locatie;
    }
    //nu mai fac pt piscina si camere ca n are sens
    string getTipCamera(int pozitie){
        if (pozitie >= 0 && pozitie < this->nrCamere && this->tipuriCamere != nullptr){
            return this->tipuriCamere[pozitie];
        }
        else{
            return "";
        }
    }
    // la fel si pentru preturi
    Adresa getAdresa(){
        return this->adresa;
    }
#pragma endregion
#pragma region setteri
    void setDenumire(const char* denumire){
        if (denumire != nullptr){
            delete[] this->denumire;
            this->denumire = new char[strlen(denumire)+1];
            strcpy(this->denumire, denumire);
        }
    }
    void setLocatie(string locatie){
        if (locatie.length() > 0){
            this->locatie = locatie;
        }
    }
    void setNrStele(int nrStele){
        if (nrStele >=1 && nrStele <= 5){
            this->nrStele = nrStele;
        }
    }
    void setArePiscina(bool piscina){
        this->arePiscina = piscina;
    }
    void setCamere(int nrCamere, string* tipuri, float* preturi){
        if (nrCamere >= 0 && tipuri != nullptr && preturi != nullptr){
            this->nrCamere = nrCamere;
            delete[] this->tipuriCamere;
            this->tipuriCamere = new string[nrCamere];
            for (int i=0; i<nrCamere; i++){
                this->tipuriCamere[i] = tipuri[i];
            }
            delete[] this->preturiCamere;
            this->preturiCamere = new float[nrCamere];
            for (int i=0; i<nrCamere; i++){
                this->preturiCamere[i] = preturi[i];
            }
        }
        else{
            delete[] this->tipuriCamere;
            delete[] this->preturiCamere;
            this->nrCamere = 0;
            this->tipuriCamere = nullptr;
            this->preturiCamere = nullptr;
        }
    }
    void setAdresa(Adresa adresa){
        this->adresa = adresa;
    }
#pragma endregion
    //metode
#pragma region metode
    float calculeazaPretMediu(){
        float suma = 0;
        float medie = 0;
        if (this->nrCamere > 0 && this->preturiCamere != nullptr){
            for (int i=0; i<this->nrCamere; i++){
                suma += this->preturiCamere[i];
            }
            medie = suma/this->nrCamere;
            return medie;
        }
        else{
            return 0;
        }
    }
    float calculeazaPretMaxim(){
        float max = 0;
        if (this->nrCamere > 0 && this->preturiCamere != nullptr){
            max = preturiCamere[0];

            for (int i=0; i<this->nrCamere; i++){
                if (preturiCamere[i] > max){
                    max = preturiCamere[i];
                }
            }
            return max;
        }
        else{
            return 0;
        }
    }

#pragma endregion
    //OPERATORUL >>
    //ne permite sa citim atributele unui obiect de la tastatura
#pragma region operator >>
    friend istream& operator>>(istream& in, Hotel& h){
        char buffer[100];
        cout << "Introduceti denumirea: ";
        in >> buffer;
        delete[] h.denumire;
        h.denumire = new char[strlen(buffer)+1];
        strcpy(h.denumire, buffer);
        
        cout << "Locatie: ";
        in >> h.locatie;
        cout << "Nr. stele: ";
        in >> h.nrStele;
        cout << "Are piscina?(0/1): ";
        in >> h.arePiscina;

        cout << "Nr. camere: ";
        in >> h.nrCamere;
        delete[] h.preturiCamere;
        delete[] h.tipuriCamere;
        if (h.nrCamere > 0){
            h.tipuriCamere = new string[h.nrCamere];
            h.preturiCamere = new float[h.nrCamere];
            for (int i=0; i<h.nrCamere; i++){
                cout << "Tip: ";
                in >> h.tipuriCamere[i];
                cout << "Pret: ";
                in >> h.preturiCamere[i];
            }
        }
        else{
            h.nrCamere = 0;
            h.preturiCamere = nullptr;
            h.tipuriCamere = nullptr;
        }
        in >> h.adresa;
        return in;
    }
    //getter pentru orasul hotelului
    string getOrasHotel(){
        return adresa.getOras();
    }

#pragma endregion

#pragma region operatori: +, +=, -, -=, >, <, ==, !=, ++ prefixat, ++ postfixat, -- la fel, [], !, (), operator cast
    //operatorul +
    Hotel operator+(float suma){
        Hotel copie(*this);
        for (int i=0; i<this->nrCamere; i++){
            copie.preturiCamere[i] += suma;
        }
        return copie;
    }
    //operator +=
    Hotel& operator+=(float suma){
        for (int i=0; i<this->nrCamere; i++){
            this->preturiCamere[i] += suma;
        }
        return* this;
    }

    Hotel operator-(float scadere){
        Hotel copie(*this);
        for (int i=0; i<copie.nrCamere; i++){
            copie.preturiCamere[i] -= scadere;
            if (copie.preturiCamere[i] < 0){
                copie.preturiCamere[i] = 0;
            }
        }
        return copie;
    }
    Hotel& operator-=(float scadere){
        for (int i=0; i<this->nrCamere; i++){
            this->preturiCamere[i] -= scadere;
            if (this->preturiCamere[i] < 0){
                this->preturiCamere[i] = 0;
            }
        }
        return *this;
    }
    //operatori de comparatie
    //operator >
    bool operator>(const Hotel& h){
        if (this->nrStele > h.nrStele){
            return true;
        }
        else{
            return false;
        }
    }
    bool operator<(const Hotel& h){
        if (this->nrStele < h.nrStele){
            return true;
        }
        else{
            return false;
        }
    }
    bool operator==(const Hotel& h){
        if (this->nrStele == h.nrStele && this->locatie == h.locatie){
            return true;
        }
        else{
            return false;
        }
    }
    bool operator!=(const Hotel& h){
        if (this->nrStele != h.nrStele || this->locatie != h.locatie){
            return true;
        }
        else{
            return false;
        }
    }

    //operator ++ prefixat
    Hotel& operator++(){
        if (this->nrStele < 5){
            this->nrStele++;
        }
        return* this;
    }
    //operator ++ postfixat
    Hotel operator++(int){
        Hotel copie(*this);
        if (this->nrStele < 5){
            this->nrStele++;
        }
        return copie;
    }
    //operator -- prefixat
    Hotel& operator--(){
        if (this->nrStele > 1){
            this->nrStele--;
        }
        return* this;
    }
    //operator postfixar--
    Hotel operator--(int){
        Hotel copie(*this);
        if (this->nrStele > 1){
            this->nrStele--;
        }
        return copie;
    }

    //operator de indexare
    //vrem sa returnam pretul unei camere, iar camerele sunt de tip float
    /*
    float operator[](int pozitie){
        if (this->preturiCamere != nullptr && pozitie>=0 && pozitie < this->nrCamere){
            return this->preturiCamere[pozitie];
        }
        else{
            return -1;
        }
    }
    */
    //vrem sa returnam tipul unei camere
    string operator[](int pozitie){
        if (this->tipuriCamere != nullptr && pozitie >=0 && pozitie < this->nrCamere){
            return this->tipuriCamere[pozitie];
        }
        else{
            return "Pozitie invalida";
        }
    }
    /*
    //operator !
    bool operator!(){
        return !this->arePiscina;
    }
    bool operator!(){
        return !this->nrCamere;
    }
    */

    //operator de apel de functie
    float operator()(){
        if (this->preturiCamere != nullptr && this->nrCamere>0){
            float suma = 0;
            float medie;
            for (int i=0; i<this->nrCamere; i++){
                suma += this->preturiCamere[i];
            }
            medie = suma/this->nrCamere;
            return medie;
        }
        else{
            return 0;
        }
    }
    int operator()(float pretMinim){
        if (this->preturiCamere != nullptr && this->nrCamere > 0){
            int count = 0;
            for (int i=0; i<this->nrCamere; i++){
                if (this->preturiCamere[i] > pretMinim){
                    count++;
                }
            }
            return count;
        }
        else{
            return 0;
        }
    }

    //operator cast: conversia dintr un tip de data in altul
    operator int(){
        return this->nrStele;
    }
#pragma endregion


};

#pragma endregion

class HotelAllInclusive : public Hotel{
private:
    int nrMeseIncluse;
    bool areBauturiIncluse;
public:
    HotelAllInclusive() : Hotel(){
        this->nrMeseIncluse = 3;
        this->areBauturiIncluse = true;
    }
    HotelAllInclusive(const char* denumire, string locatie, int nrStele, Adresa adresa, int nrMeseIncluse, bool areBauturiIncluse) : Hotel(denumire, locatie, nrStele, adresa){
        this->nrMeseIncluse = nrMeseIncluse;
        this->areBauturiIncluse = areBauturiIncluse;
    }
    //constructor de copiere
    HotelAllInclusive(const HotelAllInclusive& h) : Hotel(h){
        this->nrMeseIncluse = h.nrMeseIncluse;
        this->areBauturiIncluse = h.areBauturiIncluse;
    }
    ~HotelAllInclusive(){

    }
    //operatorul=
    HotelAllInclusive& operator=(const HotelAllInclusive& h){
        if (this != &h){
            Hotel::operator=(h);
            this->nrMeseIncluse = h.nrMeseIncluse;
            this->areBauturiIncluse = h.areBauturiIncluse;
        }
        return* this;
    }
    //getteri
    int getNrMese(){
        return this->nrMeseIncluse;
    }
    bool getAreBauturiIncluse(){
        return this->areBauturiIncluse;
    }
    //setteri
    void setNrMeseIncluse(int nrMese){
        if (nrMese >= 1 && nrMese <= 3){
            this->nrMeseIncluse = nrMese;
        }
    }
    void setAreBauturiIncluse(bool bauturi){
        this->areBauturiIncluse = bauturi;
    }
    friend ostream& operator<<(ostream& out, const HotelAllInclusive& h){
        out << (const Hotel&)h;
        out << "Numar mese incluse: " << h.nrMeseIncluse << endl;
        out << "Are bauturi incluse?: " << (h.areBauturiIncluse ? "Da" : "Nu") << endl;
        return out;
    }
    friend istream& operator>>(istream& in, HotelAllInclusive& h){
        in >> (Hotel&)h;
        cout << "Numar mese incluse: ";
        in >> h.nrMeseIncluse;
        cout << "Are bauturi incluse? ";
        in >> h.areBauturiIncluse;
        return in;
    }

    

};




int Hotel::contor = 100;

int main(){
    /*
    Hotel h1;
    cout << h1;
    cout << endl;
    Adresa a1("Bucuresti", "Victoriei", 25);
    Hotel h2("Vegas", "Bucuresti", 5, a1);
    cout << h2;
    cout << endl;
    Hotel h3(h1);
    cout << h3;
    cout << endl;
    Hotel h4;
    h4 = h2;
    cout << h4;
    cout << endl;
    Hotel h5;
    cin >> h5;
    cout << h5;
    //Hotel h6 = h1 + 50;
    //cout << h6;
    cout << a1;
    cin >> a1;
    cout << a1;
    */
    HotelAllInclusive h1;
    cout << h1 << endl;
    Adresa a1("Bucuresti", "Victorei", 25);
    HotelAllInclusive h2("Hotel Vegas", "Bucuresti", 5, a1, 3, true);
    cout << h2 << endl;
    return 0;
}