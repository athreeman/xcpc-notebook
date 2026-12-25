
// 采用手写而非C++自带的ceil,floor可以避免数据类型转换导致的精度问题

using ll = long long;
ll floor_div(ll a, ll b) {// 向负无穷取整
    ll q = a / b;
    ll p = a % b;
    if (p < 0) q--;
    return q;
}

ll ceil_div(ll a, ll b) {// 向正无穷取整
    return -floor_div(-a, b);
}
