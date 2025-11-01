//#include <bits/stdc++.h>
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <windows.h>

using namespace std;

vector<string> HAUIs;
vector<double> HAUIs_utility;

class KFAUL
{
public:
    vector<int> tid;
    vector<double> iu;
    vector<double> mu;
    vector<int> ln;
    vector<double> smu;
    vector<int> rn;
    vector<double> emu;
};

class node
{
public:
    string item;
    KFAUL info;
};

int Item_pos(vector<string> &a, string &b);
bool isdelitem(string &a, vector<string> &b);
bool isdoneitem(node &tmp, vector<node> &Utility_List);
void Mining(node &prefix, vector<node> &re_ul, double minAU, int level);
node Construction(node &prefix, node &x, node &y, double &minAU);
double EMU_calculation(node &itemset, int level);
int iu_pos(int tid, vector<int> p_tid);

int main()
{
    Sleep(1000);

    string database("..\\database_1k.txt");
    int Tid, Quantity;
    string Item;

    vector<int> data_tid, data_quantity;
    vector<string> data_item;

    ifstream input(database);
    if (!input.is_open())
    {
        cerr << "Could not open the file - '" << database << "'" << endl;
        return EXIT_FAILURE;
    }

    while (input >> Tid >> Item >> Quantity)
    {
        data_tid.push_back(Tid);
        data_item.push_back(Item);
        data_quantity.push_back(Quantity);
    }
    input.close();

    string ext_database("..\\external_utility_1k.txt");
    double utility;
    vector<string> ext_item;
    vector<double> ext_utility;

    ifstream ext_input(ext_database);
    if (!ext_input.is_open())
    {
        cerr << "Could not open the file - '" << ext_database << "'" << endl;
        // system("pause");
        return EXIT_FAILURE;
    }

    while (ext_input >> Item >> utility)
    {
        ext_item.push_back(Item);
        ext_utility.push_back(utility);
    }
    ext_input.close();

    // first scan database

    vector<double> tu_list;
    vector<bool> tmp_auub;
    vector<double> auub;
    double iu, mu, tu, tuD;

    tmp_auub.resize(ext_item.size(), 0);
    auub.resize(ext_item.size(), 0);

    iu = 0;
    tu = 0;
    tuD = 0;
    Tid = 1;
    mu = 0;

    for (int i = 0; i < data_tid.size(); i++)
    {
        iu = ext_utility[Item_pos(ext_item, data_item[i])] * data_quantity[i];
        if (Tid == data_tid[i])
        {
            if (iu > mu)
            {
                mu = iu;
            }
            tmp_auub[Item_pos(ext_item, data_item[i])] = 1;
            tu += iu;
            // cout << "iu = " << iu << ", mu = " << mu << endl;
        }
        else
        {
            tu_list.push_back(tu);
            for (int j = 0; j < tmp_auub.size(); j++)
            {
                auub[j] += tmp_auub[j] * mu;
            }
            mu = 0;
            if (iu > mu)
            {
                mu = iu;
            }
            tmp_auub.clear();
            tmp_auub.resize(ext_item.size(), 0);
            tmp_auub[Item_pos(ext_item, data_item[i])] = 1;
            tuD += tu;
            tu = 0;
            tu += iu;
            // cout << "iu = " << iu << ", mu = " << mu << endl;
        }
        Tid = data_tid[i];
        /*
        cout << "AUUB :" << endl;
        for (int j = 0; j < auub.size(); j++)
        {
            cout << auub[j] << " ";
        }
        cout << endl;
        */
    }
    tu_list.push_back(tu);
    for (int i = 0; i < tmp_auub.size(); i++)
    {
        auub[i] += tmp_auub[i] * mu;
    }
    tmp_auub.clear();
    tuD += tu;

    /*
    cout << "TU : " << endl;
    for (int i = 0; i < tu_list.size(); i++)
    {
        cout << tu_list[i] << " ";
    }
    cout << endl
         << "Total Utility : " << tuD << endl;
    */

    /*
    cout << "AUUB : " << endl;
    for (int i = 0; i < auub.size(); i++)
    {
        cout << auub[i] << " ";
    }
    cout << endl;
    */

    double minAU = tuD * 0.001; // tuD * 0.17 tuD * 0.1055
    cout << "minAU = " << minAU << endl;

    vector<string> reori_item;
    vector<string> del_item;
    vector<double> sort_auub;
    // vector<string> del_item;
    // vector<double>().swap(tmp_auub);

    for (int i = 0; i < auub.size(); i++)
    {
        if (auub[i] >= minAU)
        {
            reori_item.push_back(ext_item[i]);
            sort_auub.push_back(auub[i]);
        }
        else
        {
            del_item.push_back(ext_item[i]);
        }
    }

    /*
    for (int i = 0; i < del_item.size(); i++)
    {
        cout << del_item[i] << " ";
    }
    cout << endl;
     */

    if (del_item.size() == auub.size()){
        cout << "no item > minAU" << endl;
        return 0;
    }

    double sort_val;
    string sort_str;
    for (int i = 1, j; i != sort_auub.size(); ++i)
    {
        sort_val = sort_auub[i];
        sort_str = reori_item[i];
        j = i - 1;
        while ((j >= 0) && (sort_auub[j] > sort_val))
        {
            sort_auub[j + 1] = sort_auub[j];
            reori_item[j + 1] = reori_item[j];
            j--;
        }
        sort_auub[j + 1] = sort_val;
        reori_item[j + 1] = sort_str;
    }


    cout << "AUUB(reorg) : " << endl;
    for (int i = 0; i < sort_auub.size(); i++)
    {
        cout << reori_item[i] << ":" << sort_auub[i] << " ";
    }
    cout << endl;
    cout << "size() : " << sort_auub.size() << endl;


    vector<double>().swap(auub);

    // second scan

    vector<node> KFAU_List;
    vector<bool> reori_item_tmp(reori_item.size(), 0);

    for (int i = 0; i < data_tid.size(); i++)
    {
        node tmp;
        if (isdelitem(data_item[i], del_item))
        {
            continue;
        }
        else
        {
            tmp.item = data_item[i];
            tmp.info.tid.push_back(data_tid[i]);
            tmp.info.iu.push_back((ext_utility[Item_pos(ext_item, data_item[i])] * data_quantity[i]));
            tmp.info.mu.push_back(0);
            tmp.info.ln.push_back(0);
            tmp.info.smu.push_back(0);
            tmp.info.rn.push_back(0);
            tmp.info.emu.push_back(0);
        }
        if (isdoneitem(tmp, KFAU_List))
        {
            for (int j = 0; j < KFAU_List.size(); j++)
            {
                if (tmp.item == KFAU_List[j].item)
                {
                    KFAU_List[j].info.tid.push_back(data_tid[i]);
                    KFAU_List[j].info.iu.push_back((ext_utility[Item_pos(ext_item, data_item[i])] * data_quantity[i]));
                    KFAU_List[j].info.mu.push_back(0);
                    KFAU_List[j].info.ln.push_back(0);
                    KFAU_List[j].info.smu.push_back(0);
                    KFAU_List[j].info.rn.push_back(0);
                    KFAU_List[j].info.emu.push_back(0);
                }
            }
        }
        else
        {
            KFAU_List.push_back(tmp);
        }
    }

    /*
    for (int i = 0; i < KFAU_List.size(); i++)
    {
        cout << "node : " << KFAU_List[i].item << endl;
        for (int j = 0; j < KFAU_List[i].info.tid.size(); j++)
        {
            cout << KFAU_List[i].info.tid[j] << " ";
            cout << KFAU_List[i].info.iu[j] << " ";
            cout << KFAU_List[i].info.mu[j] << " ";
            cout << KFAU_List[i].info.ln[j] << " ";
            cout << KFAU_List[i].info.smu[j] << " ";
            cout << KFAU_List[i].info.rn[j] << " ";
            cout << KFAU_List[i].info.emu[j] << " ";
        }
        cout << endl;
    }
     */

    vector<node> re_ul;
    for (int i = 0; i < reori_item.size(); i++)
    {
        for (int j = 0; j < KFAU_List.size(); j++)
        {
            if (KFAU_List[j].item == reori_item[i])
            {
                re_ul.push_back(KFAU_List[j]);
                break;
            }
        }
    }

    vector<node>().swap(KFAU_List);

    /*
    cout << "--------------" << endl;
    for (int i = 0; i < re_ul.size(); i++)
    {
        cout << "node : " << re_ul[i].item << endl;
        for (int j = 0; j < re_ul[i].info.tid.size(); j++)
        {
            cout << re_ul[i].info.tid[j] << " ";
            cout << re_ul[i].info.iu[j] << " ";
            cout << re_ul[i].info.mu[j] << " ";
            cout << re_ul[i].info.ln[j] << " ";
            cout << re_ul[i].info.smu[j] << " ";
            cout << re_ul[i].info.rn[j] << " ";
            cout << re_ul[i].info.emu[j] << " ";
        }
        cout << endl;
    }
     */

    double smu = 0;
    // bool foundmu = false;
    int count_ln = 0;
    int count_rn = 0;
    int index_item = 0;
    int index_mu = 0;
    int index_smu = 0;
    for (int i = 0; i < re_ul.size(); i++)
    {
        for (int j = 0; j < re_ul[i].info.tid[j]; j++)
        {
            mu = 0;
            smu = 0;
            count_rn = 0;
            count_ln = 0;
            index_item = 0;
            for (int k = i + 1; k < re_ul.size(); k++)
            {
                // smu = 0;
                // foundmu = false;
                for (int l = 0; l < re_ul[k].info.tid.size(); l++)
                {
                    if (re_ul[i].info.tid[j] == re_ul[k].info.tid[l])
                    {
                        index_item++;
                        if (re_ul[i].info.tid[j] < re_ul[k].info.tid[l])
                        {
                            break;
                        }
                        if (mu <= re_ul[k].info.iu[l])
                        {
                            mu = re_ul[k].info.iu[l];
                            index_mu = index_item;
                            count_ln = index_mu;
                            // foundmu = true;
                            // if (k == re_ul.size() - 1){smu = 0;}
                            // count_ln = k - i;
                        }
                        if (index_item > index_mu)
                        {
                            if (smu <= re_ul[k].info.iu[l])
                            {
                                smu = re_ul[k].info.iu[l];
                            }
                        }
                        else
                        {
                            smu = 0;
                        }
                        count_rn++;
                        break;
                    }
                }
                re_ul[i].info.mu[j] = mu;
                re_ul[i].info.smu[j] = smu;
                re_ul[i].info.rn[j] = count_rn;
            }
            re_ul[i].info.ln[j] = count_ln;
        }
    }

    /*
    cout << "--------------" << endl;
    for (int i = 0; i < re_ul.size(); i++)
    {
        cout << "node : " << re_ul[i].item << endl;
        for (int j = 0; j < re_ul[i].info.tid.size(); j++)
        {

            cout << "tid:" << re_ul[i].info.tid[j] << " ";
            cout << "iu:" << re_ul[i].info.iu[j] << " ";
            cout << "mu:" << re_ul[i].info.mu[j] << " ";
            cout << "ln:" << re_ul[i].info.ln[j] << " ";
            cout << "smu:" << re_ul[i].info.smu[j] << " ";
            cout << "rn:" << re_ul[i].info.rn[j] << " ";
            cout << "emu:" << re_ul[i].info.emu[j] << " ";
        }
        cout << endl;
    }
     */

    node prefix;
    int level = 1;
    double start,end;
    start = clock();
    Mining(prefix,re_ul,minAU,level);
    end = clock();

    cout << "-------HAUIs(paper):-------" << endl;
    cout << "time : " << (end - start) / CLOCKS_PER_SEC << " sec" << endl;

    if (HAUIs.size() != 0){
        /*
        for (int i = 0; i < HAUIs.size(); i ++){
            cout << HAUIs[i] << ":" << HAUIs_utility[i] << " ";
            cout << endl;
        }
        cout << endl;
        */
        cout << HAUIs.size() << endl;
    }else{
        cout << "No HAUIs" << endl;
    }

    HAUIs.clear();
    HAUIs.shrink_to_fit();

    HAUIs_utility.clear();
    HAUIs_utility.shrink_to_fit();

    data_tid.clear();
    data_tid.shrink_to_fit();
    data_quantity.clear();
    data_quantity.shrink_to_fit();

    ext_item.clear();
    ext_item.shrink_to_fit();

    ext_utility.clear();
    ext_utility.shrink_to_fit();

    tu_list.clear();
    tu_list.shrink_to_fit();

    tmp_auub.clear();
    tmp_auub.shrink_to_fit();

    auub.clear();
    auub.shrink_to_fit();

    reori_item.clear();
    reori_item.shrink_to_fit();

    del_item.clear();
    del_item.shrink_to_fit();

    sort_auub.clear();
    sort_auub.shrink_to_fit();

    reori_item_tmp.clear();
    reori_item_tmp.shrink_to_fit();

    vector<node>().swap(re_ul);

    return 0;

    //system("pause");
}

void Mining(node &prefix, vector<node> &re_ul, double minAU, int level){
    for (int i = 0; i < re_ul.size(); i++){
        double auD = 0;
        for (int j = 0; j < re_ul[i].info.iu.size(); j++){
            auD += (re_ul[i].info.iu[j] / level);
        }
        if (auD >= minAU){
            HAUIs.push_back(re_ul[i].item);
            HAUIs_utility.push_back(auD);
        }
        if (EMU_calculation(re_ul[i],level) >= minAU){
            vector<node> xex;
            node pxy;
            for (int j = i + 1; j < re_ul.size(); j++){
                pxy = Construction(prefix,re_ul[i],re_ul[j],minAU);
                if (pxy.info.tid.size() != 0){
                    xex.push_back(pxy);
                }
                //xex.push_back(Construction(prefix,re_ul[i],re_ul[j],minAU));
                //if pxy != {" "} xex 聯集 pxy
            }
            Mining(re_ul[i], xex, minAU, level + 1);
        }
    }
}

node Construction(node &prefix, node &x, node &y, double &minAU){
    node xy;
    double emu = 0;
    for (int k = 0; k < x.info.tid.size(); k++){
        emu += x.info.emu[k];
    }
    int i = 0, j = 0;
    if (prefix.item.empty()){
        while (i < x.info.tid.size() && j < y.info.tid.size()){
            if (x.info.tid[i] == y.info.tid[j]){
                xy.item = x.item + "-" + y.item;
                xy.info.tid.push_back(x.info.tid[i]);
                xy.info.iu.push_back(x.info.iu[i] + y.info.iu[j]);
                xy.info.mu.push_back(y.info.mu[j]);
                xy.info.ln.push_back(y.info.ln[j]);
                xy.info.smu.push_back(y.info.smu[j]);
                xy.info.rn.push_back(y.info.rn[j]);
                xy.info.emu.push_back(0);
                i = i + 1;
                j = j + 1;
            }else if (x.info.tid[i] < y.info.tid[j]){
                emu = emu - x.info.emu[i];
                if (emu < minAU){
                    xy.info.tid.clear();
                    return xy; // EA strategy
                }
                i = i + 1;
            }else{
                j = j + 1;
            }
        }
        return xy;
    }else {
        i = 0;
        j = 0;
        while (i < x.info.tid.size() && j < y.info.tid.size()) {
            if (x.info.tid[i] == y.info.tid[j]) {
                string str_xy = prefix.item;
                string str_x = x.item;
                string str_y = y.item;
                xy.item = str_xy + str_x.substr(str_x.find(str_xy) + str_xy.length()) +
                          " - " +
                          str_y.substr(str_y.find(str_xy) + str_xy.length());
                xy.info.tid.push_back(x.info.tid[i]);
                xy.info.iu.push_back((x.info.iu[i] + y.info.iu[j]) - prefix.info.iu[iu_pos(x.info.tid[i], prefix.info.tid)]);
                xy.info.mu.push_back(y.info.mu[j]);
                xy.info.ln.push_back(y.info.ln[j]);
                xy.info.smu.push_back(y.info.smu[j]);
                xy.info.rn.push_back(y.info.rn[j]);
                xy.info.emu.push_back(0);
                i = i + 1;
                j = j + 1;
            }else if (x.info.tid[i] < y.info.tid[j]){
                i = i + 1;
            }else{
                j = j + 1;
            }
        }
        return xy;
    }
}

double EMU_calculation(node &itemset, int level){
    double emu = 0;
    int t = 0;
    for (int i = 0; i < itemset.info.tid.size(); i++){
        if (itemset.info.mu[i] != 0){
            if (itemset.info.mu[i] > (itemset.info.iu[i] / level)){
                itemset.info.emu[i] = (itemset.info.iu[i] + (itemset.info.mu[i] * itemset.info.ln[i])) / (level + itemset.info.ln[i]); //rmub(X,T)
                if (itemset.info.smu[i] > itemset.info.emu[i]){
                    //cout << "smu > rmub" << endl;
                    //cout << "smu : " << itemset.info.smu[i] << "emu : " << itemset.info.smu[i] << endl;
                    // if smu > rmub
                    itemset.info.emu[i] = ((itemset.info.iu[i] + itemset.info.mu[i]) * itemset.info.ln[i] + (itemset.info.smu[i] * (itemset.info.rn[i] - itemset.info.ln[i]))) / (level + itemset.info.rn[i]);
                }
            }else{
                itemset.info.emu[i] = (itemset.info.iu[i] + itemset.info.mu[i]) / (level + 1);
            }
        }else{
            itemset.info.emu[i] = 0;
        }
        emu += itemset.info.emu[i];
    }
    return emu;
}

int Item_pos(vector<string> &a, string &b)
{
    int pos;
    for (int i = 0; i < a.size(); i++)
    {
        if (a[i] == b)
        {
            pos = i;
            break;
        }
    }
    return pos;
}

bool isdelitem(string &a, vector<string> &b)
{
    bool flag = false;
    for (int i = 0; i < b.size(); i++)
    {
        if (a == b[i])
        {
            flag = true;
        }
    }
    return flag;
}

bool isdoneitem(node &tmp, vector<node> &Utility_List)
{
    bool flag = false;
    for (int i = 0; i < Utility_List.size(); i++)
    {
        if (tmp.item == Utility_List[i].item)
        {
            flag = true;
        }
    }
    return flag;
}

int iu_pos(int tid, vector<int> p_tid)
{
    int pos;
    for (int i = 0; i < p_tid.size(); i++)
    {
        if (tid == p_tid[i])
        {
            pos = i;
            break;
        }
    }
    return pos;
}