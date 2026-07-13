#include <iostream>
#include <curl/curl.h>
#include <fstream>
using namespace std;

size_t write_callback(char* ptr, size_t size, size_t nmemb, void* userdata) {
    size_t realsize = size * nmemb;
    fstream* str = static_cast<fstream*> (userdata);
    str->write(ptr, realsize);
    cout.write(ptr, realsize);  //输出指定长度的内容
    
    return realsize;
}

int main() {
   
    system("chcp 65001");
    CURLcode code;
    curl_global_init(CURL_GLOBAL_DEFAULT);//初始化libcurl库
    CURL* curl = NULL;
    fstream file("test.html", ios::trunc| ios::in | ios::out|ios::binary);
    if (!file) {
        cout << "打开文件失败" << endl;
        goto done;
    }
    curl = curl_easy_init();
    if (!curl) {
        cout << "curl_easy_init failed\n";
        curl_global_cleanup();
        return -1;
    }
    //设置相关类型
    curl_easy_setopt(curl, CURLOPT_URL, "https://lib.scu.edu.cn/engine2/d/75243716/12827113/0/12172124?p=2299562");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &file);
    //curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);//不要求服务器发证书
    //curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);//不验证服务器的证书
    //curl_easy_setopt(curl, CURLOPT_CAINFO, "");
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla / 5.0 (Windows NT 10.0; Win64; x64) AppleWebKit / 537.36");



     code = curl_easy_perform(curl);
    if (code != CURLE_OK) {
        cout << "error: " << curl_easy_strerror(code) << endl;
    }
    else {
        cout << "\n ok!" << endl;
    }
done:
    file.close();
    curl_easy_cleanup(curl);//清楚CURL结构
    curl_global_cleanup();//清除libcurl结构
    return 0;
}