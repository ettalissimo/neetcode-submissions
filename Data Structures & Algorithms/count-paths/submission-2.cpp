class Solution {
public:
    // Inefficient 
    long long factoriel(int x){
        long long res = 1;
        for(int i = 0; i < x; i++){
            res = res*(x-i);
        }
        cout << res << "\n";
        return res;
    }
    // Inefficient
    int comb_recursive(int t, int s){
        // comb(t,s) = comb(t,s-1)*(t-s+1/s)
        if(s == 0) return 1;
        if(t == s) return 1;
        return comb_recursive(t,s-1)*(t-s+1/s);
    }


    // Inefficient
    int comb_pascal(int t, int s){
        // C(n,k) = C(n-1,k-1) + C(n-1,k)

        if(s == 0) return 1;
        if(t == s) return 1;
        return comb_pascal(t-1,s-1)+ comb_pascal(t-1,s);
    }    

    int comb_iterative(int t, int s){
        // comb(t,s) = (t-s+1)! / s
        // comb(t,s) = comb(t,s-1)*(t-s+1/s)
        long long res = 1;
        for(int i = 1; i <= s; ++i){
            res = res * (t-i+1)/i;
        }

        return res;
    }

    int uniquePaths(int m, int n) {
        // down or right
        // lenght of the path is always n+m-2
        // so we could see it as a m+n-2 vector with 0 or 1 values 
        // condition is: m-1 -> down (rows), n-1 -> right(columns)
        // we have to count how many probabilities we have 

        // so how to calculate it:
        // we consider the vector have all 1s 
        // we should fit in it n-1 0s 
        // which is a combination of n-1 parmi m+n-2 (Combinatoires)
        // its called binomial coefficient
        // relation general: comb(t,s) = t!/(t-s)!s!
        // (n+m-2)! / (m-1)!(n-1)! 

        // u could calculate the comb(t,s) recursivly with no factorials
        // comb(t,s) = comb(t,s-1)*(t-s+1/s)

        // or use Pascal Indentity
        // C(n,k) = C(n-1,k-1) + C(n-1,k)

        // int ans = (int) factoriel(n+m-2)/(factoriel(m-1)*factoriel(n-1));
        return (int) comb_iterative(n+m-2,n-1);
    }
};
