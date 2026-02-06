
#ifndef LESSONS_LAB10_H
#define LESSONS_LAB10_H
//#include "iostream"
//#include "laba4.h"
//#include "laba5.h"
//#include "lab6.h"
//#include "lab7.h"
//#include "lab8.h"
//#include "lab9.h"
#include "algorithm"

bool searchBin(const int a[],int size_b,int element){
    int left = 0;
    int right = size_b-1;
    int mid = (left + right)/2;
    while (left <= right){
        if(a[mid] == element){
            return true;
        }else if(a[mid] > element){
            right = mid-1;
            mid = (right + left)/2;
        }else{
            left = mid +1;
            mid = (right + left)/2;
        }
    }
    return false;
}
bool searchBinRec(int a[],int size,int element){
    int left = 0;
    int right = size -1;
    if(left <= right){
        return false;
    }
    if(a[left] == element){
        return true;
    }
    return true;
}
void binarySearchEqualOrMore( int* a, const int n,int *b,int size) {
    for (int i = 0; i < size; ++i) {
        int left = -1;
        int right = n;
        while (right - left > 1) {
            int middle = (left + right) / 2;
            if (a[middle] <= b[i]){
                left = middle;
            }else{
                right = middle;
            }
        }
        std::cout<<right;
    }
}

void binarySearchEqualOrLess(int* a,int n,int b[], int size) {
    for (int i = 0; i < size; ++i) {
        int left = -1;
        int right = n;
        while (right - left > 1) {
            int middle = (left + right) / 2;
            if (a[middle] < b[i])
                left = middle;
            else
                right = middle;
        }
        std::cout<< left+2;
    }
}

int binarySearchEqualOrLess1(int* a,int n,int element) {
    int left = -1;
    int right = n;
    while (right - left > 1) {
        int middle = (left + right) / 2;
        if (a[middle] < element)
            left = middle;
        else
            right = middle;
    }
    return left+1;
}
int binarySearchEqualOrMore1( int* a, const int n,int element) {
    int left = -1;
    int right = n;
    while (right - left > 1) {
        int middle = (left + right) / 2;
        if (a[middle] <= element){
            left = middle;
        }else{
            right = middle;
        }
    }
    return right;

}
void searchBinElement(){
    int size_a;
    std::cin>>size_a;
    int a[size_a];
    for (int i = 0; i < size_a; ++i) {
        std::cin>>a[i];
    }
    int size_b;
    std::cin>>size_b;
    int b[size_b];
    for (int i = 0; i < size_b; ++i) {
        std::cin>>b[i];
    }
    for (int i = 0; i < size_b; ++i) {
        if(searchBin(a,size_a,b[i])){
            std::cout<<"Yes";
        }else{
           std::cout<<"No";
        }

    }

}
//void F(){
//
//    int n;
//    std::cin>>n;
//    int c[n] ;
//    for (int i = 0; i < n; ++i) {
//        std::cin>>c[i];
//    }
//    selectionSortRec1(c,n);
//    int k;
//    std::cin>>k;
//    int amount = 0;
//    for (int i = 0; i < k; ++i) {
//        int a,b;
//        std::cin>>a>>b;
//        std::cout<<binarySearchEqualOrMore1(c,n,b) - binarySearchEqualOrLess1(c,n,a);
//    }
//}
//void task1_10(){
//    int n,k;
//    std::cin>>n>>k;
//    int c[n] ;
//    for (int i = 0; i < n; ++i) {
//        std::cin>>c[i];
//    }
//    double right = c[getMaxElementIndex(c,n)];
//    double left = 0.0;
//    while (right - left > 1e-7){
//        int res = 0;
//        double m = (left + right)/2;
//        for (int i = 0; i < n; ++i) {
//            res += (int)(c[i]/m);
//        }
//        if(res >= k) {
//            left = m;
//        }else{
//            right = m;
//        }
//    }
//    std::cout<<right;
//}
int min2(int x,int y){
    return x < y ? x:y;
}
//void task_2_10(){
//    int n,x,y;
//    std::cin>>n>>x>>y;
//    int max = max2(x,y);
//    int min = min2(x,y);
//    int amount_second = min;
//    n-=1;
//    int cof = 0;
//    while (n){
//        cof+=min;
//        amount_second+=min;
//        n-=1;
//        if(n == 0){
//            break;
//        }
//        if(cof >= max){
//            cof-=max;
//            n-=1;
//        }
//    }
//    if(x % y !=0 && y%x != 0){
//        amount_second -=max % min;
//    }
//    std::cout<<amount_second;
//}
//void task3_10(){
//    int n,x,y;
//    std::cin>>n>>x>>y;
//    int max1 = max2(x,y);
//    int min = min2(x,y);
//    n--;
//
//    int left = 0;
//    int right = max1*n;
//    while (right >= left){
//        int amount_minets = (right + left) / 2;
//        if(amount_minets / y + amount_minets / x >= n){
//            right = amount_minets - 1;
//        }else{
//            left = amount_minets + 1;
//        }
//    }
//    std::cout<<left+min;
//}
void task_4_10(){
    int n,k;
    std::cin>>n>>k;

    int left = 0;
    int right = n;
    while (left <= right){
        int mid = (left + right)/2;
        int copy_mid = mid;
        int sum = mid;
        while (mid > 0){
            sum += mid/k;
            mid/=k;
        }
        if(sum >= n){
            right = copy_mid-1;
        }else{
            left = copy_mid+1;
        }
    }
    std::cout<<left;
}
void task_10_5(){
    long q;
    std::cin >> q;
    for (long i = 0; i < q; ++i) {
        long long k, n, a, b;
        std::cin >> k >> n >> a >> b;
        if (k - n * b <= 0) {
            std::cout << -1 << std::endl;
            continue;
        }
        long long left = 0;
        long long right = n;
        while (left <= right) {
            long long mid = (left + right) / 2;
            if (k - (mid * a + (n - mid) * b) > 0) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        std::cout << left-1 << std::endl;
    }
}
void task_10_6(){
    long n,t;
    std::cin>>n>>t;
    std::vector<long> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin>>a[i];
    }
    int left = 0;
    int right = left;
    int sum = 0;
    int max_length = 0;
    int sum_end = 0;
    while (right < n){
        sum+=a[right];
        sum_end++;
        if(sum > t){
            if(max_length < right - left){
                max_length = right - left;
            }
            sum_end --;
            sum -= a[left];
            left++;
        }
        right++;
    }
    if(max_length >= sum_end){
        std::cout<<max_length;
    }else{
        std::cout<<sum_end;
    }
}
void task_10_7(){
    int n,m;
    std::cin>>n>>m;
    std::vector<long> a(n);
    for (int i = 0; i < n; ++i) {
        int d,h;
        std::cin>>d>>h;
        a[i] = d * h;
    }
    std::vector<long> b(m);
    for (int i = 0; i < m; ++i) {
        std::cin >> b[i];
    }
    int left_1 = 0;
    int left_2 = 0;
    long long sum = a[0];
    while (left_2 < m){
        if(sum >= b[left_2]){
            std::cout<<left_1 +1<<std::endl;
            left_2++;

        }else{
            left_1++;
            sum+=a[left_1];
        }
    }
}
void task10_8(){
//    long n,h;
//    std::cin>>n>>h;
//    std::vector<long> a(n);
//    for (long i = 0; i < n; ++i) {
//        std::cin>>a[i];
//    }
//
//    long left = 0;
//    long right = n;
//    long long sum = 0;
//    while (left <= right){
//        long m = (left+right)/2;
//        std::vector<long> temp (a.begin(),a.begin()+m);
//        std::sort(temp.begin(),temp.begin() + m, comp);
//        for (size_t i = 0; i < m; i+=2) {
//            sum += temp[i];
//        }
//        if(sum > h){
//            right = m -1 ;
//        }else{
//            left = m +1;
//        }
//        sum = 0;
    }
//    std::cout<<right;
//}
void task_10_9(){
    int n;
    std::cin>>n;
    std::vector<int> r(n);
    std::vector<int> f(n);
    for (int i = 0; i < n; ++i) {
        std::cin>>r[i];
    }
    for (int i = 0; i < n; ++i) {
        std::cin>>f[i];
    }
    int res = 0;
    std::vector<int> vec(n);
    for (int i = 0; i < n; ++i) {
        vec[i] = r[i] - f[i];
    }
    std::sort(vec.begin(),vec.end());
    for (int i = 0; i < n; ++i) {
        int left = i +1;
        int right = n-1;
        int pos = n;
        while (left <= right){
            int mid = (left + right)/2;
            if (vec[i] + vec[mid] > 0) {
                pos = mid;
                right = mid - 1;
            } else {
                left = mid + 1;
            }
        }
        res += (n- pos);
    }

    std::cout<<res;
}
void task_10_10(){
    int n;
    std::cin>>n;
    std::vector<int> v(n);
    for (int i = 0; i < n; ++i) {
        std::cin>>v[i];
    }
    int answer = 0;
    int min_el = INT_MAX;
    for (int i = 0; i < n; ++i) {
        int k = (v[i] - i + n-1)/n;
        if(k <0){
            k = 0;
        }
        int time = i + k*n;

        if(min_el > time){
            min_el = time;
            answer = i+1;
        }
    }
    std::cout<<answer;
}
void task_10_11(){
    int n,k;
    std::cin>>n>>k;
    std::vector<int> vec(n);
    for (int i = 0; i < n; ++i) {
        std::cin>>vec[i];
    }
    std::sort(vec.begin(),vec.end());
    int answer = 0;
    int mid = n/2;
    int count = 0;
    int count1 = 0;
    int sum = 0;
    int i = mid;
    int flag = vec[mid];
    while (i < n-1) {
        int res = vec[i + 1] - vec[i];
        if(res != 0){
            count++;
            flag+=res;
        }
        count1++;
        sum += count1 * res;
        if (sum > k) {
            answer = sum - count * res;
            break;
        } else if (sum == k) {
            answer =  k;
            break;
        }else{
            answer = sum;
        }
        i++;
    }
    if(i == n-1){
        flag += (k -sum)/(count1+1);
    }
    std::cout<<flag ;
}
void task_10_11(){
    long long n,k;
    std::cin>>n>>k;
    std::vector<long long > vec(n);
    for (long long i = 0; i < n; ++i) {
        std::cin>>vec[i];
    }
    std::sort(vec.begin(),vec.end());
    long long el_passed_sum = 0;
    long long sum = 0;
    long long mid = n/2;
    long long answer = vec[mid];
    long long i = mid;
    long long res = 0;
    while (i < n-1) {
        res = vec[i + 1] - vec[i];
        el_passed_sum++;
        sum += el_passed_sum * res;
        if (sum > k) {
            sum -= el_passed_sum*res;
            el_passed_sum--;
            break;
        }
        answer+=res;
        i++;
    }
    answer += (k - sum) / (el_passed_sum + 1);
    std::cout << answer ;
}
std::pair<long long ,long long > findMaxEl(std::vector<long long >& v){
    long long  max_el = v[0];
    long long sum = v[0];
    for (int i = 1; i < v.size(); ++i) {
        if(max_el < v[i]){
            max_el = v[i];
        }
        sum+=v[i];
    }
    return {max_el,sum};
}
void task_10_12(){
    long long  n,k;
    std::cin>>n>>k;
    std::vector<long long > vec(n);
    for (size_t i = 0; i < n; ++i) {
        std::cin>>vec[i];
    }
    long long l = findMaxEl(vec).first;
    long long r = findMaxEl(vec).second;
    long long  answer = r;
    while (l <= r){
        long long  quantity_split = 1;
        long long  current_sum = 0;
        long long  mid = (l + r)/2;
        for (int i = 0; i < n; ++i) {
            if(current_sum + vec[i] <= mid){
                current_sum += vec[i];
            }else{
                quantity_split++;
                current_sum = vec[i];
            }
        }
        if(quantity_split <= k){
            answer = mid;
            r = mid -1;
        }else{
            l = mid+1;
        }
    }
    std::cout<<answer;
}
void task_10_13(){
    std::string recipe;
    getline(std::cin,recipe);
    long long n_bread = 0;
    long long n_sausage = 0;
    long long n_cheese = 0;
    for (int i = 0; i < recipe.size(); ++i) {
        switch (recipe[i]) {
            case 'B':
                n_bread++;
                break;
            case 'C':
                n_cheese++;
                break;
            case 'S':
                n_sausage++;
                break;
        }
    }
    std::vector<int> stock(3);
    for (int i = 0; i < 3; ++i) {
        std::cin>>stock[i];
    }
    std::vector<int> prise(3);
    for (int i = 0; i < 3; ++i) {
        std::cin>>prise[i];
    }
    long long dollars;
    std::cin>>dollars;
    long long answer = 0;
    long long l = 0;
    long long r =1e13;
    while (l <= r){
        long long sum_money = 0;
        long long mid = (r + l)/2;
        if(n_bread > 0){
            if(mid*n_bread <= stock[0]){
                sum_money += 0;
            }else{
                sum_money += ((mid*n_bread) - stock[0])*prise[0];
            }
        }if(n_sausage > 0){
            if(mid*n_sausage <=  stock[1]){
                sum_money+=0;
            }else{
                sum_money += (mid*n_sausage -  stock[1])*prise[1];
            }
        }if(n_cheese > 0) {
            if(mid * n_cheese <=  stock[2]){
                sum_money+=0;
            }else{
                sum_money += (mid * n_cheese -  stock[2]) * prise[2];
            }
        }
        if(sum_money <= dollars){
            answer = mid;
            l = mid +1;
        }else{
            r = mid -1;
        }
    }
    std::cout<<answer;
}

long long lower_bound(std::vector<long long >&v,long long x,long long left,long long right){
    long long ans = right;
    while (left <= right){
        long long mid = (left + right)/2;
        if(v[mid] >= x){
            ans = mid;
            right = mid -1;
        }else{
            left = mid +1;
        }
    }
    return ans;
}
void task_10_14(){
    long long heros;
    std::cin >> heros;
    std::vector<long long> v(heros);
    for (size_t i = 0; i < heros; ++i) {
        std::cin>>v[i];
    }
    long long sum_v = std::accumulate(v.begin(),v.end(),0LL);
    std::sort(v.begin(),v.end());
    long long  dragons;
    std::cin>>dragons;
    for (long long  i = 0; i < dragons; ++i) {
        long long  attack,protection;
        std::cin>>attack>>protection;
        long long res = LONG_LONG_MAX;
        // если х <= поиск
        long long mid = lower_bound(v,attack,0,v.size());
        if(mid < v.size()){
            long long str= v[mid];
            long long cost = std::max(0LL,protection - (sum_v - str));
            res = std::min(res,cost);
        }
        if(mid > 0){
            long long str = v[mid-1];
            long long cost = std::max(0LL, attack - str) + std::max(0LL, protection - (sum_v - str));
            res = std::min(res,cost);
        }
        std::cout<<res<<"\n";
    }
}
int findMin(std::vector<int>& v){
    int l = 0;
    int r = v.size()-1;
    while (l < r){
        int mid = (l + r)/2;
        if(v[mid] > v[r]){
            l = mid +1;
        }else{
            r = mid;
        }
    }
    return v[r];
}
int findSqrt(int x){
    int r = x;
    int l = 0;
    while (l <= r){
        int mid = (r + l)/2;
        if(x== mid*mid){
            return mid;
        }
        if(x < mid*mid){
            r = mid -1;
        }else{
            l = mid +1;
        }
    }
    return r;
}
int findPage(int x,int page){
    int r = page;
    int l = 0;
    int res = page;
    while (l <= r){
        int mid = (r + l)/2;
        if(mid == page/x){
            res = mid;
            break;
        }else if(page/x > mid){
            l = mid +1;
            res = mid;
        }else{
            r = mid-1;
            res = mid;
        }
    }
    return res;
}
std::string findPrefiks(std::vector<std::string> v){
    std::string res = v[0];
    for (auto &i:v) {
        for (int j = 0; j < i.size(); ++j) {
            if(i[j] != res[j]){
                res = res.substr(0,j-1);
            }
        }
    }
    return res;
}
#endif //LESSONS_LAB10_H
