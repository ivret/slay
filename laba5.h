#include <array>
#include <vector>
#include "iostream"
#include <ctime>

#ifndef LESSONS_LABA5_H
#define LESSONS_LABA5_H
void task1(){
    int tasks;
    std::cin>>tasks;
    int resolve_tasks = 0;
    for (int i = 0; i < tasks; ++i) {
        bool people1,people2,people3;
        std::cin>>people1>>people2>>people3;
        if(people2 + people3 + people1 >= 2){
            resolve_tasks++;
        }
    }
    std::cout<<resolve_tasks;
}
void task2(){
    int n,k;
    std::cin>>n>>k;
    for (int i = 0; i < k; ++i) {
        if(n % 10){
            n --;
        }else{
            n /= 10;
        }
    }
    std::cout<<n;
}
void task3(){
    int n;
    std::cin>>n;
    int res = 0;
    int max_el = 0;
    for (int i = 0; i < n; ++i) {
        int a,b;
        std::cin>>a>>b;
        res = res - a + b;
        if(res > max_el){
            max_el = res;
        }
    }
    std::cout<<max_el;
}
void task4(){
    int amount_friend, height;
    std::cin >>amount_friend>>height;
    int res = 0;
    for (int i = 0; i < amount_friend; ++i) {
        int height_friend;
        std::cin>>height_friend;
        if(height < height_friend){
            res+=2;
        }else{
            res++;
        }
    }
    std::cout<<res;
}
void task5(){
    int n;
    std::cin>>n;
    int room_amount = 0;
    for (int i = 0; i < n; ++i) {
        int amount_people_is_live, max_amount_people;
        std::cin>>amount_people_is_live>>max_amount_people;
        if(2 <= max_amount_people - amount_people_is_live){
            room_amount++;
        }
    }
    std::cout<<room_amount;
}
void task6_5(){
    int guys_amount, min_participation_amount;
    int limitation = 5;
    int sum_participant=0;
    std::cin >>guys_amount>>min_participation_amount;
    for (int i = 0; i < guys_amount; ++i) {
        int participation_amount ;
        std::cin>>participation_amount;
        if(limitation - participation_amount >= min_participation_amount){
            sum_participant++;
        }
    }
    std::cout<<sum_participant/3;
}
void task7_5(){
    int n;
    std::cin>>n;
    int sum_amazing_cases = 0;
    int max_ball;
    std::cin>>max_ball;
    int min_ball = max_ball;
    for (int i = 1; i < n; ++i) {
        int ball;
        std::cin>>ball;
        if(ball > max_ball){
            max_ball = ball;
            sum_amazing_cases++;
        }else if(ball < min_ball){
            min_ball = ball;
            sum_amazing_cases++;
        }
    }
    std::cout<<sum_amazing_cases;
}

void task8_5(){
    int t;
    std::cin>>t;
    for (int i = 0; i < t; ++i) {
        int n;
        int not_even_amount = 0;
        int even_amount = 0;
        std::cin>>n;
        n *= 2;
        for (int j = 0; j < n; ++j) {
            int element;
            std::cin>>element;
            if(element % 2){
                not_even_amount++;
            }else{
                even_amount++;
            }
        }
        if(not_even_amount == even_amount){
            std::cout<<"Yes";
        }else{
            std::cout<<"No";
        }
    }

}
void task9_5(){
    int n;
    std::cin>>n;
    int polices = 0;
    int crime = 0;
    for (int i = 0; i < n; ++i) {
        int input;
        std::cin>>input;
        if(input > 0){
            polices += input;
        }else if(polices != 0){
            polices--;
        }else{
            crime++;
        }

    }
    std::cout<<crime;
}
void task10_5(){
    int x;
    std::cin>>x;
    int res_2 = 0;
    std::cout<<x/2<<std::endl;
    if(x % 2){
        for (int i = 0; i < x/2-1; ++i) {
            std::cout<<2<<" ";
        }
        std::cout<<3;
    }else{
        for (int i = 0; i < x/2; ++i) {
            std::cout<<2<<" ";
        }
    }
}
void task11_5(){
    int a,b;
    std::cin>>a>>b;
    for (int i = 1; i < 10; ++i) {
        if((a*3) > (b*2)){
            std::cout<<i;
            break;
        }else{
            a = a*3;
            b = b*2;
        }
    }

}

void task12_5(){
    int t;
    std::cin>>t;
    for (int i = 0; i < t; ++i) {
        int friend_amount;
        int width,height;
        int cut_amount = 0;
        int cof = 1;
        std::cin >> width >> height >> friend_amount;
        long  long square = static_cast<long long >(width) *height;
        while (cof < friend_amount && (square % 2 == 0)){
            if(square % 2 == 0){
                square /= 2;
                cof *= 2;
            }

        }
        if(cof >= friend_amount){
            std::cout<<"Yes";
        }else{
            std::cout<<"No";
        }
    }
}
void task13_5(){
    int n;
    std::cin >> n;

    int total = 0;
    int height = 0;
    int r = 1;
    while (total < n) {
        height++;
        total += r + (height);
        r += height +1;
    }
    if(total > n){
        std::cout<<height --;
    }else{
        std::cout<<height;
    }
}
void task14_5(){
    int t;
    std::cin>>t;
    for (int i = 0; i < t; ++i) {
        int n;
        std::cin >> n;
        int server1 = 0;
        for (int j = 0; j < n; ++j) {
            int tip;
            std::cin >> tip;
            if (tip == 1 || tip == 3) {
                server1++;
            }
        }
        std::cout << server1 ;
    }
}
void task15_5(){
    int n;
    std::cin>>n;
    int task_sum_first = 0;
    int task_sum_second = 0;
    int first_server_test_sum_luck = 0;
    int second_server_test_sum_luck  = 0;
    for (int i = 0; i < n; ++i) {
        int t,x,y;
        std::cin>>t>>x>>y;
        if(t == 1){
            first_server_test_sum_luck += x;
            task_sum_first+=10;
        }if(t  == 2){
            second_server_test_sum_luck+=x;
            task_sum_second+=10;
        }
    }
    if(task_sum_first <= first_server_test_sum_luck*2){
        std::cout<<"LIVE"<<std::endl;
    }else{
        std::cout<<"DEAD"<<std::endl;
    }
    if(task_sum_second <= second_server_test_sum_luck*2){
        std::cout<<"LIVE"<<std::endl;
    }else{
        std::cout<<"DEAD"<<std::endl;
    }
}
void task16_5(){
    int t;
    std::cin>>t;
    for (int i = 0; i < t; ++i) {
        long long s;
        std::cin>>s;
        long long total_cost  = 0;
        while (s>=10){
            long long r = s%10;
            total_cost+=s - r;
            s = s / 10 + r;
        }
        std::cout<<total_cost+s;
    }
}
void task17_5(){
    int n,k;
    std::cin>>n>>k;
    int f,t;
    std::cin>>f>>t;
    int res_max  = 0;
    if(t > k){
        res_max = f - (t-k);
    }else{
        res_max=f;
    }
    for (int i = 1; i < n; ++i) {
        std::cin>>f>>t;
        if(t > k){
            int formula = f - (t-k);
            if(formula > res_max){
                res_max =  formula;
            }
        }else{
            if(f > res_max){
                res_max = f;
            }
        }
    }
    std::cout<<res_max;
}

void task18_5() {
    clock_t start = clock();
    int t;
    std::cin>>t;
    for (int i = 0; i < t; ++i) {
        long long n;
        std::cin >> n;
        long long degree = 1;
        long long sum = 0;
        for (int j = 0; j <= n; ++j) {
            if (j == degree){
                sum -=j;
                degree *= 2;
                continue;
            }
            sum+=j;
        }
        std::cout<<sum;
    }
    clock_t end = clock();
    double duration = (double)(end - start) / CLOCKS_PER_SEC;

    std::cout << "Время выполнения: " << duration << " секунд" << std::endl;
}
long long isDegreeSum(int n){
    long long degree_sum = 1;
    long long degree = 1;
    while (degree_sum < n){
        degree *=2;
        degree_sum += degree;
    }
    return degree_sum;
}
void task18_5_1() {
    clock_t start = clock();
    int t;
    std::cin >> t;
    for (int i = 0; i < t; ++i) {
        long long n;
        std::cin >> n;
        long long res = 0;
        if(n %2){
            res = (1 + n) / 2 * n - (2 * isDegreeSum(n));
        }else{
            res = (1 + n) * (n/2) - (2 * isDegreeSum(n));
        }
        std::cout << res;
    }
    clock_t end = clock();
    double duration = (double)(end - start) / CLOCKS_PER_SEC;

    std::cout << "Время выполнения: " << duration << " секунд" << std::endl;
}
void task19_5(){
    int n,k;
    std::cin>>n>>k;
    int candies = 0;
    int candies_sum_k = 0;
    int days = 0;
    while (days < n && candies_sum_k <= k){
        int candie;
        std::cin>>candie;
        candies+=candie;

        if(candies >= 8){
            candies_sum_k += 8;
            candies-=8;
        }else{
            candies_sum_k += candies;
            candies-=candies;
        }
        days ++;
    }
    if(candies_sum_k < k){
        std::cout<<-1;
    }else{
    std::cout<<days++;
    }
}
void task20_5(){
    int n;
    std::cin>>n;
    bool is_unit = false;
    for (int i = 0; i < n; ++i) {
        int bill;
        std::cin>>bill;
        if(bill == 1){
            is_unit = true;
            break;
        }
    }
    if(is_unit){
        std::cout<<-1;
    }else{
        std::cout<<1;
    }
}
void task21_5(){
    int n,c;
    std::cin>>n>>c;
    int barrel_cost_first;
    std::cin>>barrel_cost_first;
    int max_element = 0;
    for (int i = 1; i < n; ++i) {
        int barrel_cost;
        std::cin>>barrel_cost;
        if(barrel_cost_first - barrel_cost >= max_element){
            max_element = barrel_cost_first - barrel_cost;
        }
        barrel_cost_first = barrel_cost;
    }
    std::cout << max_element - c;
}
void task22_5(){
    int n,b;
    int previous;
    std::cin>>n>>b>>previous;
    int res = 0;
    for (int i = 1; i < n; ++i) {
       int current;
       std::cin>>current;
       if(current <= previous ) {
           int remains = ((previous - current-1)/b) +1;
           current += remains*b;
           res += remains;
       }
        previous = current;
    }
    std::cout<<res;
}
#endif //LESSONS_LABA5_H


















