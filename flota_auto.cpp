//sistem de gestionare a unei flote auto
#include <iostream>
#include <cstring>
#include <string>
#include <fstream>
using namespace std;

class Asigurare{
private:
    string companie;
    float cost;
    bool esteValabila;
public:
    Asigurare(){
        this->companie = "Allianz";
        this->cost = 1500;
        this->esteValabila = true;
    }
    Asigurare(string companie, float cost, bool esteValabila){
        this->companie = companie;
        if (cost >= 0){
            this->cost = cost;
        }
        else{
            this->cost = 0;
        }
        this->esteValabila = esteValabila;
    }
    string getCompanie(){
        return this->companie;
    }
    void setCompanie(string companieNoua){
        this->companie = companieNoua;
    }
    float getCost(){
        if (this->cost >= 0){
            return this->cost;
        }
        else{
            return 0;
        }
    }
    void setCost(float costNou){
        if (costNou >= 0){
            this->cost = costNou;
        }
        else{
            this->cost = 0;
        }
    }
    bool getValabilitate(){
        return this->esteValabila;
    }
    void setValabilitate(bool valabil){
        this->esteValabila = valabil;
    }
    friend ostream& operator<<(ostream& out, const Asigurare& a){
        out << "Companie: " << a.companie << endl;
        out << "Cost: " << a.cost << endl;
        out << "Este valabila?: " << (a.esteValabila ? "DA" : "NU") << endl;
        return out; 
    }
    friend istream& operator>>(istream& in, Asigurare& a){
        in >> a.companie;
        in >> a.cost;
        if(a.cost < 0){
            a.cost = 0;
        }
        in >> a.esteValabila;
        return in;
    }
    friend ofstream& operator<<(ofstream& out, const Asigurare& a){
        out << a.companie << endl;
        out << a.cost << endl;
        out << a.esteValabila << endl;
        return out;
    }
    friend ifstream& operator>>(ifstream& in, Asigurare& a){
        in >> a.companie;
        in >> a.cost;
        in >> a.esteValabila;
        return in;
    }
};
class Masina{
private:
    Asigurare asigurare;
    const int id;
    static int contor;
    char* model;
    string marca;
    float pretInchiriere;
    bool esteDisponibila;
    int nrDotari;
    string* dotari;
public:
    Masina():id(contor++){
        this->model = new char[strlen("M1")+1];
        strcpy(this->model, "M1");
        this->marca = "BMW";
        this->pretInchiriere = 500;
        this->esteDisponibila = true;
        this->nrDotari = 3;
        this->dotari = new string[this->nrDotari];
        this->dotari[0] = "Carplay";
        this->dotari[1] = "Portbagaj";
        this->dotari[2] = "300 CP";
        
    }
    Masina(const char* model, string marca, float pretInchiriere, bool esteDisp, int nrDotari, string* dotari, Asigurare asigurare):id(contor++){
        this->model = new char[strlen(model)+1];
        strcpy(this->model ,model);
        this->marca = marca;
        this->pretInchiriere = pretInchiriere;
        this->esteDisponibila = esteDisp;
        this->nrDotari = nrDotari;
        this->dotari = new string[nrDotari];
        for(int i=0; i<nrDotari; i++){
            this->dotari[i] = dotari[i];
        }
        this->asigurare = asigurare;
    }
    Masina(const char* model, string marca):id(contor++){
        this->model = new char[strlen(model)+1];
        strcpy(this->model, model);
        this->marca = marca;
        this->pretInchiriere = 500;
        this->esteDisponibila = true;
        this->nrDotari = 0;
        this->dotari = nullptr;
    }
    Masina(const Masina& m):id(contor++){
        this->model = new char[strlen(m.model)+1];
        strcpy(this->model ,m.model);
        this->marca = m.marca;
        this->pretInchiriere = m.pretInchiriere;
        this->esteDisponibila = m.esteDisponibila;
        this->nrDotari = m.nrDotari;
        this->dotari = new string[m.nrDotari];
        for(int i=0; i<m.nrDotari; i++){
            this->dotari[i] = m.dotari[i];
        }
        this->asigurare = m.asigurare;
    }
    Masina& operator=(const Masina& m){
        if (this != &m){
            delete[] this->model;
            this->model = new char[strlen(m.model)+1];
            strcpy(this->model, m.model);

            this->marca = m.marca;
            this->pretInchiriere = m.pretInchiriere;
            this->esteDisponibila = m.esteDisponibila;
            this->nrDotari = m.nrDotari;

            delete[] this->dotari;
            this->dotari = new string[m.nrDotari];
            for (int i=0; i<m.nrDotari; i++){
                this->dotari[i] = m.dotari[i];
            }
            this->asigurare = m.asigurare;
        }
        return* this;
    }

    void setModel(const char* model){
        if (model != nullptr && strlen(model) > 0){
            delete[] this->model;
            this->model = new char[strlen(model)+1];
            strcpy(this->model, model);
        }
    }
    // la dotari se face la fel
    //nu mai stiu cum era getteru pt char*
    const char* getModel(){
        return this->model;
    }
    ~Masina(){
        delete[] this->model;
        delete[] this-> dotari;
    }
    float getPretInchiriere(){
        return this->pretInchiriere;
    }
    void setPretInchiriere(float pretInchiriere){
        if (pretInchiriere >= 0){
            this->pretInchiriere = pretInchiriere;
        }
    }
    int getNrDotari(){
        return this->nrDotari;
    }
    const string* getDotari(){
        return this->dotari;
    }
    void setDotari(int nrDotari, string* dotari){
        if (nrDotari > 0 && dotari != nullptr){
            delete[] this->dotari;
            this->nrDotari = nrDotari;
            this->dotari = new string[nrDotari];
            for (int i=0; i<nrDotari; i++){
                this->dotari[i] = dotari[i];
            }
        }
    }

    friend ostream& operator<<(ostream& out, const Masina& m){
        out << "ID: " << m.id << endl;
        out << "Model: " << m.model << endl;
        out << "Marca: " << m.marca << endl;
        out << "Pret inchiriere: " << m.pretInchiriere << endl;
        out << "Este disponibila?: " << (m.esteDisponibila ? "DA" : "NU") << endl;
        out << "Nr. dotari: " << m.nrDotari << endl;
        out << "Dotari: " << endl;
        for (int i=0; i<m.nrDotari; i++){
            out << m.dotari[i] << endl;
        }
        out << "Asigurare: " << endl;
        out << m.asigurare;
        return out;
    }
    friend istream& operator>>(istream& in, Masina& m){
        delete[] m.model;
        char buffer[100];
        in >> buffer;
        m.model = new char[strlen(buffer)+1];
        strcpy(m.model, buffer);

        in >> m.marca;
        in >> m.pretInchiriere;
        in >> m.esteDisponibila;
        in >> m.nrDotari;
        
        delete[] m.dotari;
        m.dotari = new string[m.nrDotari];
        for (int i=0; i<m.nrDotari; i++){
            in >> m.dotari[i];
        }
        in >> m.asigurare;
        return in;
    }
    Masina operator+(float suma){
        Masina copie(*this);
        copie.pretInchiriere += suma;
        return copie;
    }
    Masina operator-(float scade){
        Masina copie(*this);
        copie.pretInchiriere -= scade;
        if (copie.pretInchiriere < 0)
        {
            copie.pretInchiriere = 0;
        }        
        return copie;
    }
    Masina& operator+=(string dotareNoua){
        string* aux = new string[this->nrDotari + 1];
        for (int i=0; i<this->nrDotari; i++){
            aux[i] = this->dotari[i];
        }
        aux[this->nrDotari] = dotareNoua;
        delete[] this->dotari;
        this->dotari = aux;
        this->nrDotari++;

        return* this;
    }
    Masina& operator-=(int nr){
        if (nr > 0 && nr <= this->nrDotari){
            string* aux = new string[this->nrDotari - nr];
            for (int i=0; i<this->nrDotari - nr; i++){
                aux[i] = this->dotari[i];
            }
            delete[] this->dotari;
            this->dotari = aux;
            this->nrDotari -= nr;
        }
        return* this;
    }
    bool operator>(const Masina& m){
        if (this->pretInchiriere > m.pretInchiriere){
            return true;
        }
        else{
            return false;
        }
    }
    string operator[](int pozitie){
        if (pozitie >= 0 && pozitie < this->nrDotari){
            return this->dotari[pozitie];
        }
        else{
            return "";
        }
    }
    Masina& operator++(){
        this->pretInchiriere += 1;
        return* this;
    }
    Masina operator++(int){
        Masina copie(*this);
        this->pretInchiriere += 1;
        return copie;
    }
    Masina& operator--(){
        if (this->pretInchiriere >= 1){
            this->pretInchiriere -= 1;
        }
        return* this;
    }
    Masina operator--(int){
        Masina copie(*this);
        if (this->pretInchiriere >= 1){
            this->pretInchiriere -= 1;
        }
        return copie;
    }
    bool operator!(){
        this->esteDisponibila = !this->esteDisponibila;
        return this->esteDisponibila;
    }
    float operator()(int nrZile){
        if (nrZile > 0){
            return this->pretInchiriere * nrZile;
        }
        else{
            return 0;
        }
    }
    explicit operator int(){
        return this->nrDotari;
    }
    operator float(){
        return this->pretInchiriere;
    }
    bool operator==(const Masina& m){
        if(this->marca == m.marca && string(this->model) == string(m.model) && this->pretInchiriere == m.pretInchiriere){
            return true;
        }
        else{
            return false;
        }
    }
    //getter si setter pentru asigurare
    Asigurare getAsigurare(){
        return this->asigurare;
    }
    void setAsigurare(Asigurare asigurare){
        this->asigurare = asigurare;
    }
    friend ofstream& operator<<(ofstream& out, const Masina& m){
        out << m.asigurare << endl;
        out << m.model << endl;
        out << m.marca << endl;
        out << m.pretInchiriere << endl;
        out << m.esteDisponibila << endl;
        out << m.nrDotari << endl;
        for (int i=0; i<m.nrDotari; i++){
            out << m.dotari[i] << endl;
        }
        return out;
    }

    friend ifstream& operator>>(ifstream& in, Masina& m){
        in >> m.asigurare;
        delete[] m.model;
        char buffer[100];
        in >> buffer;
        m.model = new char[strlen(buffer)+1];
        strcpy(m.model, buffer);
        in >> m.marca;
        in >> m.pretInchiriere;
        in >> m.esteDisponibila;
        in >> m.nrDotari;
        delete[] m.dotari;  
        m.dotari = new string[m.nrDotari];
        for(int i=0; i<m.nrDotari; i++){
            in >> m.dotari[i];
        }
        return in;
    }
};  

class MasinaElectrica : public Masina{
private:
    int autonomie;
    float capacitateBaterie;
public:
    MasinaElectrica() : Masina(){
        this->autonomie = 450;
        this->capacitateBaterie = 75;
    }
    MasinaElectrica(const char* model, string marca, float pretInchiriere, bool esteDisp, int nrDotari, string* dotari, Asigurare asigurare, int autonomie, float capacitate) : Masina (model, marca, pretInchiriere, esteDisp, nrDotari, dotari, asigurare){
        this->autonomie = autonomie;
        this->capacitateBaterie = capacitate;
    }
    MasinaElectrica (const MasinaElectrica& me) : Masina(me){
        this->autonomie = me.autonomie;
        this->capacitateBaterie = me.capacitateBaterie;
    }
    MasinaElectrica& operator=(const MasinaElectrica& me){
        if (this != &me){
            Masina::operator=(me);
            this->autonomie = me.autonomie;
            this->capacitateBaterie = me.capacitateBaterie;
        }
        return* this;
    }
    friend ostream& operator<<(ostream& out, const MasinaElectrica& me){
        out << (const Masina&)me;
        out << "Autonomie: " << me.autonomie << endl;
        out << "Capacitate baterie: " << me.capacitateBaterie << endl;
        return out;
    }
    friend istream& operator>>(istream& in, MasinaElectrica& me){
        in >> (Masina&)me;
        in >> me.autonomie;
        in >> me.capacitateBaterie;
        return in;  
    }
    bool operator==(const MasinaElectrica& me){
        if (Masina::operator==(me) && this->autonomie == me.autonomie && this->capacitateBaterie == me.capacitateBaterie){
            return true;
        }
        else{
            return false;       
        }
    }
    float calculeazaCostIncarcare(float pretKWh){
        if (pretKWh > 0){
            return this->capacitateBaterie*pretKWh;
        }
        else{
            return 0;
        }
    }
    int getAutonomie(){
        return this->autonomie;
    }
    void setAutonomie(int autonomieNoua){
        if (autonomieNoua >= 0){
            this->autonomie = autonomieNoua;
        }
    }
    float getCapacitateBaterie(){
        return this->capacitateBaterie;
    }
    void setCapacitateBat(float capNoua){
        if (capNoua >= 0){
            this->capacitateBaterie = capNoua;
        }
    }
};

int Masina::contor = 100; 

int main(){
    Asigurare a1;
    Asigurare a2("Groupama", 1800, true);
    cout << a2 << endl;

    string dotari[] = {"Carplay", "Navigatie", "Camera"};

    // Constructori
    Masina m1;
    Masina m2("A5", "Audi", 350, true, 3, dotari, a2);
    Masina m3("Golf", "Volkswagen");
    Masina m4(m2);

    // Operator =
    m3 = m2;

    // Afisare
    cout << m2 << endl;

    // Operatori + si -
    Masina m5 = m2 + 100.0f;
    Masina m6 = m2 - 50.0f;

    // Operatori += si -=
    m2 += string("Senzori");
    m2 -= 1;

    // Comparatii
    cout << (m1 == m2) << endl;
    cout << (m1 > m2) << endl;

    // Operator []
    cout << m2[0] << endl;

    // Incrementare si decrementare
    ++m2;
    m2++;
    --m2;
    m2--;

    // Operator !
    cout << !m2 << endl;

    // Operator ()
    cout << m2(5) << endl;

    // Conversii
    int nrDotari = (int)m2;
    float pret = m2;

    cout << nrDotari << endl;
    cout << pret << endl;

    // Compozitie
    m2.setAsigurare(a1);
    cout << m2.getAsigurare() << endl;

    // Mostenire
    MasinaElectrica me1;
    MasinaElectrica me2("Model3", "Tesla", 450, true, 3, dotari, a2, 500, 80);

    MasinaElectrica me3(me2);
    me1 = me2;

    cout << me2 << endl;
    cout << (me1 == me2) << endl;
    cout << me2.calculeazaCostIncarcare(2.5) << endl;

    // Fisiere text
    ofstream fout("asigurare.txt");
    fout << a1;
    fout.close();

    ifstream fin("asigurare.txt");
    fin >> a2;
    fin.close();

    ofstream fout2("masina.txt");
    fout2 << m1;
    fout2.close();

    ifstream fin2("masina.txt");
    fin2 >> m2;
    fin2.close();
    cout << m2 << endl;
    // Fisiere binare - scrii tu aici mai tarziu


    return 0;
}
