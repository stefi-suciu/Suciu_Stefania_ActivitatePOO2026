/*
Atribut	Tip de date
id	const int
contor	static int
denumire	char*
brand	string
pret	float
memorieRAM	int
esteDisponibil	bool
nrAccesorii	int
accesorii	string*
preturiAccesorii	float*
*/

#include <iostream>
#include <string>
#include <cstring>
using namespace std;

class Procesor{
private:
    string producator;
    string model;
    int nrNuclee;
public:
    Procesor(){
        this->producator = "Intel";
        this->model = "i5";
        this->nrNuclee = 8;
    }
    Procesor(string producator, string model, int nrNuclee){
        this->producator = producator;
        this->model = model;
        this->nrNuclee = nrNuclee;
    }
    friend ostream& operator<<(ostream& out, const Procesor& p){
        out << "Producator: " << p.producator << endl;
        out << "Model: " << p.model << endl;
        out << "Nr. nuclee: " << p.nrNuclee << endl;
        return out;
    }
    friend istream& operator>>(istream& in, Procesor& p){
        cout << "Producator: ";
        in >> p.producator;
        cout << "Model: ";
        in >> p.model;
        cout << "Nr. nuclee: ";
        in >> p.nrNuclee;
        return in;
    }
    int getNrNuclee(){
        return this->nrNuclee;
    }
};

class Laptop{
private:
    Procesor procesor;
    const int id;
    static int contor;
    char* denumire;
    string brand;
    float pret;
    int memorieRAM;
    bool esteDisponibil;
    int nrAccesorii;
    string* accesorii;
    float* preturiAccesorii;
public:
    Laptop():id(contor++){
        this->denumire = new char[strlen("Macbook")+1];
        strcpy(this->denumire, "Macbook");

        this->brand = "Apple";
        this->pret = 5600;
        this->memorieRAM = 16;
        this->esteDisponibil = true;
        this->nrAccesorii = 2;
        this->accesorii = new string[this->nrAccesorii];
        this->accesorii[0] = "Incarcator";
        this->accesorii[1] = "Sticker";
        this->preturiAccesorii = new float[this->nrAccesorii];
        this->preturiAccesorii[0] = 120;
        this->preturiAccesorii[1] = 0;
    }
    Laptop(const char* denumire, string brand, float pret, int memorieRAM):id(contor++){
        this->denumire = new char [strlen(denumire)+1];
        strcpy(this->denumire, denumire);

        this->brand = brand;
        this->pret = pret;
        this->memorieRAM = memorieRAM;
        this->esteDisponibil = true;
        this->nrAccesorii = 0;
        this->accesorii = nullptr;
        this->preturiAccesorii = nullptr;
    }
    Laptop(const char* denumire, string brand, float pret, int memorieRAM, bool esteDisp, int nrAcc, string* acc, float* pretAcc, Procesor procesor):id(contor++){
        this->denumire = new char [strlen(denumire)+1];
        strcpy(this->denumire, denumire);

        this->brand = brand;
        this->pret = pret;
        this->memorieRAM = memorieRAM;
        this->esteDisponibil = esteDisp;
        this->nrAccesorii = nrAcc;
        this->accesorii = new string[nrAcc];
        for (int i=0; i<nrAcc; i++){
            this->accesorii[i] = acc[i];
        }
        this->preturiAccesorii = new float[nrAcc];
        for (int i=0; i<nrAcc; i++){
            this->preturiAccesorii[i] = pretAcc[i];
        }
        this->procesor = procesor;
    }
    ~Laptop(){
        delete[] this->denumire;
        delete[] this->accesorii;
        delete[] this->preturiAccesorii;
    }
    Laptop(const Laptop& l):id(contor++){
        
        this->denumire = new char[strlen(l.denumire)+1];
        strcpy(this->denumire, l.denumire);

        this->brand = l.brand;
        this->pret = l.pret;
        this->memorieRAM = l.memorieRAM;
        this->esteDisponibil = l.esteDisponibil;
        this->nrAccesorii = l.nrAccesorii;
        this->accesorii = new string[l.nrAccesorii];
        for (int i=0; i<l.nrAccesorii; i++){
            this->accesorii[i] = l.accesorii[i];
        }
        this->preturiAccesorii = new float[l.nrAccesorii];
        for (int i=0; i<l.nrAccesorii; i++){
            this->preturiAccesorii[i] = l.preturiAccesorii[i];
        }
        this->procesor = l.procesor;

    }
    Laptop& operator=(const Laptop& l){
        if (this != &l){
            delete[] this->denumire;
            this->denumire = new char[strlen(l.denumire)+1];
            strcpy(this->denumire, l.denumire);

            this->brand = l.brand;
            this->pret = l.pret;
            this->memorieRAM = l.memorieRAM;
            this->esteDisponibil = l.esteDisponibil;
            this->nrAccesorii = l.nrAccesorii;
            delete[] this->accesorii;
            this->accesorii = new string[l.nrAccesorii];
            for (int i=0; i<l.nrAccesorii; i++){
                this->accesorii[i] = l.accesorii[i];
            }
            delete[] this->preturiAccesorii;
            this->preturiAccesorii = new float[l.nrAccesorii];
            for (int i=0; i<l.nrAccesorii; i++){
                this->preturiAccesorii[i] = l.preturiAccesorii[i];
            }
            this->procesor = l.procesor;
        }
        return* this;
    }
    string getAccesoriu(int pozitie){
        if (pozitie >= 0 && pozitie < this->nrAccesorii){
            return this->accesorii[pozitie];
        }
        else{
            return "Pozitie invalida";
        }
    }
    void setDenumire(const char* denumire){
        if (denumire != nullptr){
            delete[] this->denumire;
            this->denumire = new char[strlen(denumire)+1];
            strcpy(this->denumire, denumire);
        }
    }
    void setAccesorii(int nrAccesorii, string* acc, float* pretAcc){
        if (nrAccesorii > 0 && acc != nullptr && pretAcc != nullptr){
            this->nrAccesorii = nrAccesorii;
            delete[] this->accesorii;
            this->accesorii = new string[nrAccesorii];
            for (int i=0; i<nrAccesorii; i++){
                this->accesorii[i] = acc[i];
            }
            delete[] this->preturiAccesorii;
            this->preturiAccesorii = new float[nrAccesorii];
            for (int i=0; i<nrAccesorii; i++){
                this->preturiAccesorii[i] = pretAcc[i];
            }
        }
    }
    friend ostream& operator<<(ostream& out, const Laptop& l){
        out << "ID: " << l.id << endl;
        out << "Denumire: " << l.denumire << endl;
        out << "Brand: " << l.brand << endl;
        out << "Pret: " << l.pret << endl;
        out << "Memorie RAM: " << l.memorieRAM << " GB" << endl;
        out << "Disponibil: " << (l.esteDisponibil ? "Da" : "Nu") << endl;
        out << "Numar accesorii: " << l.nrAccesorii << endl;

        out << "Accesorii: " << endl;
        for (int i = 0; i < l.nrAccesorii; i++){
            out << l.accesorii[i] << " - " 
            << l.preturiAccesorii[i] << " lei" << endl;
        }
        out << "Procesor: " << l.procesor << endl;

        return out;
    }
    friend istream& operator>>(istream& in, Laptop& l){
        cout << "Denumire: ";
        char buffer[100];
        in >> buffer;
        delete[] l.denumire;
        l.denumire = new char[strlen(buffer)+1];
        strcpy(l.denumire, buffer);
        cout << "Brand: ";
        in >> l.brand;
        cout << "Pret: ";
        in >> l.pret;
        cout << "Memorie RAM: ";
        in >> l.memorieRAM;
        cout << "Disponibil: ";
        in >> l.esteDisponibil;
        cout << "Numar accesorii: ";
        in >> l.nrAccesorii;
        delete[] l.accesorii;
        delete[] l.preturiAccesorii;
        if (l.nrAccesorii > 0){
            cout << "Accesorii: ";
            l.accesorii = new string[l.nrAccesorii];
            for (int i=0; i<l.nrAccesorii; i++){
                in >> l.accesorii[i];
            }
            cout << "Preturi: ";
            l.preturiAccesorii = new float[l.nrAccesorii];
            for (int i=0; i<l.nrAccesorii; i++){
                in >> l.preturiAccesorii[i];
            }
        }
        else{
            l.nrAccesorii = 0;
            l.accesorii = nullptr;
            l.preturiAccesorii = nullptr;
        }
        cout << "Procesor: ";
        in >> l.procesor;
        return in;
    }
    //operator +
    Laptop operator+(float suma){
        Laptop copie(*this);
        for (int i=0; i<this->nrAccesorii; i++){
            copie.preturiAccesorii[i] += suma;
        }
        return copie;
    }
    Laptop& operator+=(float suma){
        for (int i=0; i<this->nrAccesorii; i++){
            this->preturiAccesorii[i] += suma;
        }
        return* this;
    }
    bool operator==(const Laptop& l){
        if (this->brand == l.brand && this->memorieRAM == l.memorieRAM && this->nrAccesorii == l.nrAccesorii){
            for (int i=0; i<this->nrAccesorii; i++){
                if (this->accesorii[i] != l.accesorii[i]){
                    return false;
                }
            }
            for (int i=0; i<this->nrAccesorii; i++){
                if (this->preturiAccesorii[i] != l.preturiAccesorii[i]){
                    return false;
                }
            }
            return true;
        }
        else{
            return false;
        }
    }
    //operatorul ++ prefixat
    Laptop& operator++(){
        this->memorieRAM += 8;
        return* this;        
    }
    //operatorul++ postfixat
    Laptop operator++(int){
        Laptop copie(*this);
        this->memorieRAM += 8;
        return copie;
    }
    //operatorul []
    float operator[](int pozitie){
        if (pozitie >= 0 && pozitie < this->nrAccesorii){
            return this->preturiAccesorii[pozitie];
        }
        else{
            return -1;  
        }
    }
    //operator !
    bool operator!(){
        return !this->esteDisponibil;
    }
    float operator()(){
        if (this->nrAccesorii > 0 && this->preturiAccesorii != nullptr){
            float suma = 0;
            float medie;
            for (int i=0; i<this->nrAccesorii; i++){
                suma += this->preturiAccesorii[i];
            }
            medie = suma / this->nrAccesorii;
            return medie;
        }
        else{
            return 0;
        }
    }
    int operator()(float pretMinim){
        if (this->preturiAccesorii != nullptr && this->nrAccesorii > 0){
            int count = 0;
            for (int i=0; i<this->nrAccesorii; i++){
                if (this->preturiAccesorii[i] > pretMinim){
                    count++;
                }
            }
            return count;
        }
        else{
            return 0;
        }
    }
    explicit operator int(){
        return this->memorieRAM;
    }
    Procesor getProcesor(){
        return this->procesor;
    }
    void setProcesor(Procesor procesor){
        this->procesor = procesor;
    }
    int getNucleeLaptop(){
        return this->procesor.getNrNuclee();
    }
};
int Laptop::contor = 100;

class LaptopGaming : public Laptop{
private:
    string placaVideo;
    int memorieVideo;
public: 
    LaptopGaming() : Laptop(){
        this->placaVideo = "Nvidia RTX 4060";
        this->memorieVideo = 8;
    }
    LaptopGaming(const char* denumire, string brand, float pret, int memorieRAM, string placaVideo, int memorieVideo) : Laptop(denumire, brand, pret, memorieRAM){
        this->placaVideo = placaVideo;
        this->memorieVideo = memorieVideo;
    }
    LaptopGaming (const LaptopGaming& lg) : Laptop(lg){
        this->placaVideo = lg.placaVideo;
        this->memorieVideo = lg.memorieVideo;
    }
    ~LaptopGaming(){

    }
    LaptopGaming& operator=(const LaptopGaming& lg){
        if (this != &lg){
            Laptop::operator=(lg);
            this->placaVideo = lg.placaVideo;
            this->memorieVideo = lg.memorieVideo;
        }
        return* this;
    }
    friend ostream& operator<<(ostream& out, const LaptopGaming& lg){
        out << (const Laptop&)lg;
        out << "Placa video: " << lg.placaVideo << endl;
        out << "Memorie video: " << lg.memorieVideo << endl;
        return out;
    }
    friend istream& operator>>(istream& in, LaptopGaming& lg){
        in >> (Laptop& )lg;
        cout << "Placa video: ";
        in >> lg.placaVideo;
        cout << "Memorie video: ";
        in >> lg.memorieVideo;
        return in;
    }
    string getPlacaVideo(){
        return this->placaVideo;
    }
    int getMemorieVideo(){
        return this->memorieVideo;
    }
    void setPlacaVideo(string placaVideo){
        if (placaVideo.length() > 0){
            this->placaVideo = placaVideo;
        }
    }
    void setMemorieVideo(int memVideo){
        if (memVideo > 0){
            this->memorieVideo = memVideo;
        }
    }
    bool operator==(const LaptopGaming& lg){
        if(Laptop::operator==(lg) && this->placaVideo == lg.placaVideo && this->memorieVideo == lg.memorieVideo){
            return true;
        }
        else{
            return false;
        }

    }
    LaptopGaming operator+(float suma){
        LaptopGaming copie(*this);
        copie.Laptop::operator+=(suma);
        return copie;
    }


};  


int main(){
    Laptop l1;
    cout << l1 << endl; //apelare constructor fara parametri
    Laptop l2("Vivobook", "ASUS", 5000, 16);
    cout << l2 << endl; //apelare constructor cu parametri
    string acc[] = {"Mouse", "Tastatura", "Mousepad"};
    float pretAcc[] = {100, 300, 50};

    Procesor p1("AMD", "Ryzen 5", 16);
    Laptop l3("Zenbook", "Lenovo", 4000, 8, true, 3, acc, pretAcc, p1); // constructor cu toti parametri
    cout << l3 << endl;

    Laptop l4(l1);
    cout << l4 << endl; //constructor de copiere

    Laptop l5;
    l5 = l3;
    cout << l5 << endl; //operator =

    l2 = l1 + 50;
    l3 += 50;

    cout << l2 << endl;
    cout << l3 << endl;
    if (l1 == l2){ //operator ==
        cout << "Laptopurile sunt egale";
    }
    else{
        cout << "Laptopurile nu sunt egale";
    }

    ++l1;
    cout << l1 << endl; //operator ++ prefixat, memoria lui l1 creste cu 8 gb ram
    Laptop l6 = l1++; // operator postfixat
    cout << l1 << endl;
    cout << l6 << endl;

    cout << l2[0] << endl; //afisez pretul primul accesoriu
    cout << !l1 << endl; // 1 daca laptopul nu este disponibil si 0 daca e disponibil

    cout << l3() << endl; // pretul mediu al accesoriilor
    cout << l3(100) << endl; //cate au pretul accesoriilor mai mare de 100
    cout << (int)l1 << endl;

    Procesor p2("AMD", "Ryzen 7", 8);
    l1.setProcesor(p2);
    cout << l1;

    LaptopGaming lg1;
    cout << lg1;
    LaptopGaming lg2("Legion 5", "ASUS", 10200, 16, "RTX 4060", 8);

    if (lg1 == lg2){
        cout << "Laptopurile sunt egale.";
    }
    else{
        cout << "Laptopurile sunt diferite";
    }


    return 0;

}