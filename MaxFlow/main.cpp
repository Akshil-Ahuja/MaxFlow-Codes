//
//  main.cpp
//  MaxFlow
//
//  Created by Akshil Ahuja on 11/07/24.
//

// Random Network Generator
// 2nd April 2024

#include <iostream>
#include <chrono>
#include "ManyTree.h"
using namespace std;

void solve(){
    
    auto start = std::chrono::high_resolution_clock::now();
    
    NetworkGen network(100000, 5, 1000000);
    network.generate();
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "Execution time: " << duration << " ms" << std::endl;
}

int main(){
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t=1;
  while(t--){
    solve();
  }

  return 0;
}
