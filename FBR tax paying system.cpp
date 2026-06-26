#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class TaxPayer {    
protected:
    string PayerName;
    string PayerType;
    double tax_rate;

    double PropertyCost;
public:
//======Parametrized Constructor
    TaxPayer(string pn, string pt, double tr) 
    : PayerName(pn), PayerType(pt), tax_rate(tr), PropertyCost(0.0){}

//=====Pure Virtual functions
    virtual double CalcWithHoldingTax() = 0;
    virtual void DetailInfo() = 0;

//=======Setter Function to set Property Cost
    void set_PropertyCost(double cost) {
        this->PropertyCost = cost;
    }

/*======Virtual Destructor======*/
    virtual ~TaxPayer() = default;
};

class FilerTaxPayer : public TaxPayer {  // Concrete class
private:
    string ntn;
    int nFilerYears = 3;
public:
//======Parametrized constructor
    FilerTaxPayer(string pn, string pt, double tr, string nt)
    : TaxPayer(pn, pt, tr), ntn(nt) {}

//======Overridden Function
    double CalcWithHoldingTax() override {
        return (this->PropertyCost *(this->tax_rate / 100.0));
    }

//======Print Details
    void DetailInfo() override {
        cout<<"=======Filer Tax Payer=======\n"
        <<"Payer Name: "<<this->PayerName
        <<"\nPayer Type: "<<this->PayerType
        <<"\nNational Tax Number: " << this->ntn
        <<"\nProperty Cost: "<<fixed<<setprecision(3)<<this->PropertyCost
        <<"\nTax Rate: "<<fixed<<setprecision(3)<<this->tax_rate<<"%"
        <<"\nWithholding Tax: " <<fixed<<setprecision(3)<< CalcWithHoldingTax()
        <<"\nNumber of Years from which the Payer is filer: " << this->nFilerYears
        <<"\n******************************************"
        << endl;
    }

//======Destructor
    ~FilerTaxPayer() override {
        cout <<"====Destructor of FilerTaxPayer called for " <<this->PayerName<<endl;
    }
};

class NonFilerTaxPayer : public TaxPayer {
private:
    bool isEligible;
public:
    // ====== Constructor
    NonFilerTaxPayer(string pn, string pt, double tr)
    : TaxPayer(pn, pt, tr), isEligible(false) {}

//======Overridden Tax Calculation
    double CalcWithHoldingTax() override {
        if (PropertyCost <= 3000000) {
            isEligible = true;
            return (this->PropertyCost *(this->tax_rate / 100.0)); // 5% Tax
        } else {
            isEligible = false;
            return  0.0;
        }
    }

// ====== Overridden Details View
    void DetailInfo() override {
    //=======Trigger tax calculation first
        double tax = CalcWithHoldingTax(); 
        cout <<"=======Non-Filer Tax Payer=======\n" 
        <<"Payer Name: "<<this->PayerName 
        <<"\nPayer Type: "<<this->PayerType
        <<"\nProperty Cost: "<<fixed<<setprecision(2)<<this->PropertyCost
        <<"\nTax Rate: "<<fixed<<setprecision(2)<<this->tax_rate<<"%"
        <<endl;
        if (isEligible) {
            cout<<"Eligible: YES\n"
            <<"Withholding Tax: " <<fixed<<setprecision(2)<< tax << "\n";
        }else{
            cout<<"Eligible: NO\n"
            <<"Not Eligible to Buy Property above 30 lac\n";
        }
        cout<<"************************************************"<<endl;
    }

//======Destructor
    ~NonFilerTaxPayer() override {
        cout <<"====Destructor of NonFilerTaxPayer called for "<<this->PayerName << endl;
    }
};

int main() {
    TaxPayer *tp = nullptr; 
    double cost;
    cout << "Enter The Cost of Property to buy: ";
    cin >> cost;

    cout << "\n******* FBR Tax Paying Management System *******"<<endl;
//=====Creating Filer Tax Payer Dynamicly
    tp = new FilerTaxPayer("Umar", "Filer", 2.5, "17301507");
    tp->set_PropertyCost(cost);
    tp->CalcWithHoldingTax(); 
    tp->DetailInfo();
    delete tp;
//=====Creating NonFiler Tax Payer Dynamicly
    tp = new NonFilerTaxPayer("Ahmed", "Non-Filer", 5.0);
    tp->set_PropertyCost(cost);
    tp->CalcWithHoldingTax(); 
    tp->DetailInfo();
    delete tp;

    system("pause");
    return 0;
}
