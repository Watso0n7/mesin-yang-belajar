#include <bits/stdc++.h>
using namespace std;

vector<pair<double, double>> dataset; // x = luas, y = harga
vector<double> preds; // prediksi y
vector<double> err; // error 
double β[2] = {0.0f, 0.0f};
double lrW = 5e-6;
double lrB = 0.05;
double dw, db; // dw = β[1], db = β[0]

void read_csv(string S){ // dahlah
    vector<vector<long long>> d;
    ifstream file(S);

    string line;
    while(getline(file, line)){
        vector<string> row;
        stringstream ss(line);
        string cell;

        while(getline(ss, cell, ',') && cell != ""){
            row.push_back(cell);
        }
        dataset.push_back({stoll(row[1]), stoll(row[0])});
    }
}


double f(double x){ // fungsi brok
    return β[0] + (β[1] * x);
}

double MSE(int n) {
    double loss = 0.0;
    for (int i = 0; i < n; i++) {
        double diff = dataset[i].second - f(dataset[i].first);
        loss += diff * diff; // pangkat dua
    }
    return loss / n;
}

void predict(int n) {
    preds.assign(n, 0.0);
    err.clear();
    err.reserve(n);

    double sumERR = 0.0;
    for (int i = 0; i < n; i++) {
        preds[i] = f(dataset[i].first);
        double e = preds[i] - dataset[i].second;
        err.push_back(e);
        sumERR += e; // disini guweh puyeng
    }

    double sumdewe = 0.0;
    for (int i = 0; i < n; i++) {
        sumdewe += dataset[i].first * err[i];
    }

    dw = sumdewe / n;
    db = sumERR / n;

    β[1] -= lrW * dw;
    β[0] -= lrB * db;
}

signed main(){
    string s; cin >> s;
    read_csv(s);

    int n = dataset.size();
    for (int i = 0; i < n; i++) {
        predict(n);
        err.clear();
        if (i % 100 == 0) {
            cout << "MSE: " << fixed << setprecision(2) << MSE(n) << "\n"; // debuggs
        }
    }

    cout << fixed << setprecision(3) << "f(x) = " << β[0] << " + " << β[1] << "x " << "\n";
    return 0;
}