#include <iostream>
#include <iomanip>
using namespace std;

const int MAX = 11;
const int INF = 1000000;

string tinh[MAX] ={"Ha Noi","Thai Nguyen","Bac Ninh","Bac Giang","Uong Bi","Hai Phong","Hai Duong",
                   "Hung Yen","Phu Ly","Hoa Binh","Son Tay"};
int a[MAX][MAX];

void create_graph()
{
    for(int i = 0; i < MAX; i++)
        for(int j = 0; j < MAX; j++)
            a[i][j] = 0;

    a[0][6] = a[6][0] = 1;     
    a[6][7] = a[7][6] = 2;    
    a[7][8] = a[8][7] = 3;     
    a[8][0] = a[0][8] = 4;     
    a[0][9] = a[9][0] = 5;     
    a[0][10] = a[10][0] = 6;   
    a[0][1] = a[1][0] = 7;     
    a[0][2] = a[2][0] = 8;     
    a[2][3] = a[3][2] = 9;     
    a[3][4] = a[4][3] = 10;    
    a[2][4] = a[4][2] = 11;    
    a[4][5] = a[5][4] = 12;    
    a[6][5] = a[5][6] = 13;   
}

void in_ten_cua_cac_dinh()
{
    cout << "\n Cac dinh: \n";
    for(int i = 0; i < MAX; i++)
        cout << i << " : " << tinh[i] << endl;
}

void in_ma_tran_ke()
{
    cout << "\nMa tran ke:\n\n";
    for(int i = 0; i < MAX; i++){
        for(int j = 0; j < MAX; j++)
            cout << setw(3) << a[i][j];
        cout << endl;
    }
}

void Dijkstra(int s, int t)
{
    int d[MAX];
    int truoc[MAX];
    bool da_tham[MAX];

    for(int i = 0; i < MAX; i++)
    {
        d[i] = INF;
        truoc[i] = -1;
        da_tham[i] = false;
    }

    d[s] = 0;

    for(int i = 0; i < MAX; i++)
    {
        int u = -1;
        int MIN = INF;
        for(int j = 0; j < MAX; j++)
        {
            if(!da_tham[j] && d[j] < MIN)
            {
         MIN = d[j];
                u = j;
            }
        }

        if(u == -1)
            break;

        da_tham[u] = true;
        for(int v = 0; v < MAX; v++)
        {
            if(a[u][v] != 0 && !da_tham[v])
            {
                if(d[v] >= d[u] + a[u][v])
                {
                    d[v] = d[u] + a[u][v];
                    truoc[v] = u;
                }
            }
        }
    }

    if(d[t] == INF)
    {
        cout << "\nKhong co duong di!\n";
        return;
    }

    int duong_di[MAX];
    int dem = 0;
    int x = t;

    while(x != -1)
    {
        duong_di[dem++] = x;
        x = truoc[x];
    }

    cout << "\nDuong di ngan nhat tu " << tinh[s] << " den " << tinh[t] << ":\n";

    for(int i = dem - 1; i >= 0; i--)
    {
        cout << duong_di[i] << "(" << tinh[duong_di[i]] << ")";
        if(i != 0)
            cout << " -> ";
    }
    cout << "\n Tong trong so: \n" << d[t] << endl;
}
int main()
{
    create_graph();

    in_ten_cua_cac_dinh();
    in_ma_tran_ke();

    // Điểm đầu s = 9 (Hoa Binh), Điểm cuối t = 4 (Uong Bi)
    int s = 9, t = 4; 
    
    cout << "\n Dijkstra: ";
    Dijkstra(s, t);

    return 0;
}