
#include <iostream>
#include <map>
#include <set>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <string>
#include <vector>
#include <math.h>
#include <algorithm>
#include <windows.h>
#include "numeric"
#include <climits>
#include <cctype>
#include <cfloat>
//#include "lab10.h"
#define N 3
#ifndef LESSONS_LAB12_H
#define LESSONS_LAB12_H
struct Point{
    double x;
    double y;
};
void inputPoint(Point *p){
    double x,y;
    std::cout<<"input value 2";
    std::cin>>x>>y;
    p->x = x;
    p->y = y;
}
void outputPoint(Point p){
    std::cout<<round(p.x*1000)/1000<<':'<<round(p.y*1000)/1000<<std::endl;
}
void inputPoints(Point *v,int n){
    for (int i = 0; i < n; ++i) {
        inputPoint(&v[i]);
    }
}

void outputPoints(Point *p, int n){
    for (int i = 0; i < n; ++i) {
        outputPoint(p[i]);
    }
}

Point getMiddlePoint(Point p1, Point p2){
    Point p {0,0};
    p.x = (p2.x + p1.x)/2;
    p.y = (p2.y + p1.y)/2;
    return p;
}

bool isEqualPoint(Point p1, Point p2){
    return fabs(p1.x - p2.x) <= DBL_EPSILON && fabs(p1.y - p2.y) <= DBL_EPSILON;
}
bool isPointBetween(Point p1, Point p2, Point p3){
    Point p = getMiddlePoint(p1,p2);
    return isEqualPoint(p,p3);
}
void swapCoordinates(Point *p){
    double t = p->x;
    p->x = p->y;
    p->y = t;
}

void swapPoints(Point *p1, Point *p2){
    Point p {p1->x,p1->y};
    p1->x = p2->x;
    p1->y = p2->y;
    p2->x = p.x;
    p2->y = p.y;
}

double getDistance(Point p1, Point p2){
    return sqrt((fabs(p1.x - p2.x) *fabs(p1.x - p2.x)) + fabs(p1.y - p2.y) *fabs(p1.y - p2.y));
}

int comparePoint(const void* a,const void* b){
    Point *p1 = (Point*) a;
    Point *p2 = (Point*) b;
    if(p1->x < p2->x){
        return 1;
    }if(p1->x > p2->x){
        return -1;
    }
    if(p1->y < p2->y){
        return 1;
    }if(p1->y > p2->y){
        return -1;
    }
    return 0;
}
int compPointCentre(const void* a,const void*b){
    Point *p1 = (Point*)a;
    Point *p2 = (Point*)b;
    Point p0 = {0,0};
    double dis = getDistance(*p1,p0);
    double dis1 = getDistance(*p2,p0);
    if(dis > dis1)return -1;
    if(dis < dis1)return 1;
    return 0;
}
struct Line {
    double a;
    double b;
    double c;
};
void inputLine(Line *Line){
    double a,b,c;
    std::cin>>a>>b>>c;
    Line->a = a;
    Line->b = b;
    Line->c = c;
}

Line getLineByPoints(Point p1, Point p2){
    Line line = {0,0,0};
    line.a = (p1.y - p2.y);
    line.b = (p1.x - p2.x);
    line.c = p2.x*p1.y-p1.x*p2.y;
    return line;
}
bool isParallel(Line l1, Line l2){
    if(l1.b == 0 || l2.b == 0){
        return false;
    }
    double Eps = 1e-9;
    return (fabs(l1.a*l2.b - l2.a*l1.b)) < Eps;
}

bool isPerpendicular(Line l1, Line l2){
    double Eps = 1e-9;
    return l1.a*l2.a + l1.b*l2.b < Eps;
}
void outputLineEquation(Line Line){
    std::cout<<'a'<<Line.a<<'+'<<'b'<<Line.b<<'+'<<'c'<<Line.c;
}

void printIntersectionPoint(Line l1, Line l2){
    if(isParallel(l1,l2)){
        if(l1.c == l2.c){
            std::cout<<"parallel";
        }else{
            std::cout<<"no intersection";
        }
        return;
    }
    double x = (l2.c*l1.b - l2.b*l1.c)/(l1.a*l2.b - l2.a*l1.b);
    std::cout<<x<<std::endl;
    std::cout<<(-l2.c - l2.a*x)/l2.b;
}
struct Circle{
    Point center;
    double r;
};

void inputCircle(Circle& a){
    inputPoint(&a.center);
    double r;
    std::cin>>r;
    a.r = r;
}
void inputCircles(std::vector<Circle> &a, size_t n){
    for (int i = 0; i < n; ++i) {
        inputCircle(a[i]);
    }
}
void outputCircle(Circle a){
    outputPoint(a.center);
    std::cout<<std::endl<<a.r;
}

void outputCircles(Circle *a, size_t n){
    for (int i = 0; i < n; ++i) {
        outputCircle(a[i]);
    }
}
bool hasOneOuterIntersection(Circle c1, Circle c2){
    double eps = 1e-9;
    double  res = getDistance(c1.center,c2.center);
    if(res - (c1.r + c2.r) < eps){
        return true;
    }else{
        return false;
    }
}
bool isCircleInCircle(Circle c1,Circle c2){
    double d = getDistance(c1.center,c2.center);
    if(d + c2.r <= c1.r){
        return true;
    }else{
        return false;
    }
}
Circle getCircleMaxInCircles(){
    int n;
    int res = 0;
    int current = 0;
    std::cin>>n;
    std::vector<Circle> c(n);
    inputCircles(c,n);
    Circle c1 = c[0];
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if(i != j){
                if(isCircleInCircle(c[i],c[j])){
                    current ++;
                }

            }
        }
        if(current > res || (current == res && c[i].r < c1.r)){
            res = current;
            c1 = c[i];
        }
        current = 0;
    }
    return c1;
}
void getCircleMaxInCircles1(int n,std::vector<Circle>& c,std::vector<int>&v){
    int current = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if(i != j){
                if(isCircleInCircle(c[i],c[j])){
                    current++;
                }

            }
        }
        v[i] = (current);
        current = 0;
    }

}
void sortCircle(){
    int n;
    std::cin>>n;
    std::vector<Circle> c(n);
    inputCircles(c,n);
    std::vector<int> v(n);
    getCircleMaxInCircles1(n,c,v);
    std::vector<std::pair<int,Circle>> d(n);
    for (int i = 0; i < n; ++i) {
        d[i] = {v[i],c[i]};
    }

    std::sort(d.begin(),d.end(),
              [](auto& a,auto& b){
                        if(a.first == b.first){
                            return a.second.r<b.second.r;
                        }
                        return a.first < b.first;
    });
    for (int i = 0; i < n; ++i) {
        std::cout<<d[i].first<<std::endl;
        std::cout<<d[i].second.r<<std::endl;
        std::cout<<d[i].second.center.x<<std::endl;
        std::cout<<d[i].second.center.y<<std::endl;
        std::cout<<"-------";

    }
}

struct Fraction {
    int numerator; // числитель
    int denumerator; // знаменатель
};
void inputFraction(Fraction *f){
    char s;
    std::cin>>f->numerator>>s>>f->denumerator;
}
void inputFractions(std::vector<Fraction>& f){
    for (auto & i : f) {
        inputFraction(&i);
    }
}

void outputFraction(Fraction f){
    std::cout<<f.numerator<<'/'<<f.denumerator;
}
void outputFractions(std::vector<Fraction>f){
    for (auto i : f) {
        outputFraction(i);
    }
}
int gcd(int a, int b){
    if(a % b== 0){
        return b;
    }
    return gcd(b,a%b);
}
int lcm(int a, int b){
    int res = gcd(a,b);
    res *= (a/res) * (b/res);
    return res;
}
void simpleFraction(Fraction *f){
    int d = gcd(f->numerator,f->denumerator);
    std::cout<<f->numerator / d<<'/';
    std::cout<<f->denumerator / d;

}

Fraction mulFractions(Fraction f1, Fraction f2){
    Fraction f3 = {0,0};
    int g0 = f1.numerator*f2.numerator;
    int g = f1.denumerator*f2.denumerator;
    int d = gcd(g0,g);
//    std::cout<<g0/d<<'/'<<g/d;
    f3.numerator = g0/d;
    f3.denumerator = g/d;
    return f3;
}

Fraction divFractions(Fraction f1, Fraction f2){
    int d = gcd(f1.numerator*f2.denumerator,f1.denumerator*f2.numerator);
    return {f1.numerator*f2.denumerator/d,f1.denumerator*f2.numerator/d};
}
void outputFrac(Fraction f){
    std::cout<<f.numerator<<'/'<<f.denumerator;
}

Fraction addFractions(Fraction f1, Fraction f2){
    int d = f1.numerator*f2.denumerator + f2.numerator*f1.denumerator;
    int s = f1.denumerator*f2.denumerator;
    int a = gcd(d,f1.denumerator*f2.denumerator);
    return {d/a,s/a};
}
Fraction subFractions(Fraction f1, Fraction f2){
    int d = f1.numerator*f2.denumerator - f2.numerator*f1.denumerator;
    int s = f1.denumerator*f2.denumerator;
    int a = gcd(d,f1.denumerator*f2.denumerator);
    return {d/a,s/a};
}
Fraction addFractions1(Fraction &f1, Fraction& f2){
    int d = f1.numerator*f2.denumerator + f2.numerator*f1.denumerator;
    int s = f1.denumerator*f2.denumerator;
    int a = gcd(d,f1.denumerator*f2.denumerator);
    f1.numerator = d/a;
    f1.denumerator = s/a;
    return f1;
}
Fraction sumFractions(std::vector<Fraction> &f){
    Fraction d = f[0];
    for (int i = 1; i < f.size(); ++i) {
        addFractions1(d,f[i]);
    }
    return d;
}

#define N_MARKS 5
struct Student {
    char surname[20];
    std::vector<int> marks;
};
bool isGoodStudent(Student& d){
    for (const auto & i :d.marks) {
        if(i <= 2){
            return false;
        }
    }
    return true;
}
int removePassersbyStudent(std::vector<Student>& s){
    int j = 0;
    for (int i = 0; i < s.size(); ++i) {
        if(isGoodStudent(s[i])){
            s[j] = s[i];
            j++;
        }
    }
    return j;
}
void print(std::vector<Student>& s,int size){
    for (int i = 0; i < size; ++i) {
        std::cout<<s[i].surname<<std::endl;
    }
}
struct Time{
    int hour;
    int min;
    int s;
};
void sort1(std::vector<Time>& s){
    std::sort(s.begin(),s.end(),[](const auto& a,const auto& b){
        if(a.hour > b.hour){
            return a.hour < b.hour;
        }else if(a.hour == b.hour){
            return a.min > b.min;
        }
        return a.s<b.s;

    });
}
Time time(Time t1,Time t2){
    return  {t1.hour - t2.hour,t1.min - t2.min,t1.s - t2.s};
}
void print1(std::vector<Time>& s,int size){
    for (int i = 0; i < size; ++i) {
        std::cout<<s[i].hour<<'/'<<s[i].min<<'/'<<s[i].s<<std::endl;
    }
}
void print12(Time s){
    std::cout<<s.hour<<'/'<<s.min<<'/'<<s.s<<std::endl;

}
#endif //LESSONS_LAB12_H
