#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <cstring>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <GLFW/glfw3.h>

using namespace std;

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long c = b;
        b = a % b;
        a = c;
    }
    return a;
}

long long extendedEuclid(long long a, long long b, long long& x, long long& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }

    long long x1, y1;
    long long g = extendedEuclid(b, a % b, x1, y1);

    x = y1;
    y = x1 - (a / b) * y1;

    return g;
}

long long findD(long long e, long long phi) {
    long long x, y;
    long long g = extendedEuclid(e, phi, x, y);

    if (g != 1) {
        return -1;
    }

    if (x < 0) {
        x = x + phi;
    }

    return x;
}

long long modPow(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp = exp / 2;
    }

    return result;
}

vector<long long> encryptText(string text, long long e, long long n) {
    vector<long long> encrypted;

    for (int i = 0; i < text.length(); i++) {
        long long m = (unsigned char)text[i];
        long long c = modPow(m, e, n);
        encrypted.push_back(c);
    }

    return encrypted;
}

string decryptText(vector<long long> encrypted, long long d, long long n) {
    string decrypted = "";

    for (int i = 0; i < encrypted.size(); i++) {
        long long m = modPow(encrypted[i], d, n);
        decrypted += (char)m;
    }

    return decrypted;
}

void saveToFile(string filename, long long e, long long n, vector<long long> encrypted) {
    ofstream file(filename);

    if (!file.is_open()) {
        return;
    }

    file << e << endl;
    file << n << endl;

    for (int i = 0; i < encrypted.size(); i++) {
        file << encrypted[i] << " ";
    }

    file.close();
}

vector<long long> loadFromFile(string filename, long long& e, long long& n) {
    vector<long long> encrypted;
    ifstream file(filename);

    if (!file.is_open()) {
        return encrypted;
    }

    file >> e;
    file >> n;

    string line;
    getline(file, line);
    getline(file, line);

    stringstream ss(line);
    long long num;

    while (ss >> num) {
        encrypted.push_back(num);
    }

    file.close();

    return encrypted;
}

string encryptedVectorToString(vector<long long> encrypted) {
    string result = "";

    for (int i = 0; i < encrypted.size(); i++) {
        result += to_string(encrypted[i]);
        result += " ";
    }

    return result;
}

int main() {
    if (!glfwInit()) {
        cout << "Failed to init GLFW";
        return 1;
    }

    const char* glsl_version = "#version 130";

    GLFWwindow* window = glfwCreateWindow(900, 600, "RSA Encryption System", NULL, NULL);
    if (window == NULL) {
        cout << "Failed to create window";
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    static int p = 17;
    static int q = 23;
    static char inputText[256] = "hello";

    static string encryptedText = "";
    static string decryptedText = "";
    static string statusText = "";

    static long long n = 0;
    static long long phi = 0;
    static long long e = 17;
    static long long d = 0;

while (!glfwWindowShouldClose(window)) {
    glfwPollEvents();

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("RSA Encryption System", NULL, ImGuiWindowFlags_AlwaysAutoResize);

    ImGui::Text("Enter RSA input values");
    ImGui::Spacing();

    ImGui::SetNextItemWidth(220);
    ImGui::InputInt("Prime p", &p);

    ImGui::SetNextItemWidth(220);
    ImGui::InputInt("Prime q", &q);

    ImGui::SetNextItemWidth(220);
    ImGui::InputText("Text", inputText, IM_ARRAYSIZE(inputText));

    ImGui::Spacing();

    if (ImGui::Button("Encrypt", ImVec2(120, 30))) {
        n = (long long)p * q;
        phi = (long long)(p - 1) * (q - 1);

        if (gcd(e, phi) != 1) {
            statusText = "e is not suitable";
            encryptedText = "";
            decryptedText = "";
        }
        else if (n <= 255) {
            statusText = "n is too small";
            encryptedText = "";
            decryptedText = "";
        }
        else {
            d = findD(e, phi);

            vector<long long> encrypted = encryptText(inputText, e, n);
            encryptedText = encryptedVectorToString(encrypted);
            decryptedText = decryptText(encrypted, d, n);

            statusText = "Encryption done";
        }
    }

    ImGui::SameLine();

    if (ImGui::Button("Save to file", ImVec2(120, 30))) {
        if (encryptedText.empty()) {
            statusText = "Nothing to save";
        } else {
            vector<long long> encrypted = encryptText(inputText, e, n);
            saveToFile("rsa_data.txt", e, n, encrypted);
            statusText = "Saved to rsa_data.txt";
        }
    }

    ImGui::SameLine();

    if (ImGui::Button("Load and decrypt", ImVec2(140, 30))) {
        long long e_file, n_file;
        vector<long long> loaded = loadFromFile("rsa_data.txt", e_file, n_file);

        if (loaded.empty()) {
            statusText = "Could not load file";
        } else {
            n = (long long)p * q;
            phi = (long long)(p - 1) * (q - 1);
            d = findD(e, phi);

            encryptedText = encryptedVectorToString(loaded);
            decryptedText = decryptText(loaded, d, n_file);
            statusText = "Loaded from file";
        }
    }

    ImGui::Separator();
    ImGui::Text("RSA values");
    ImGui::Text("n = %lld", n);
    ImGui::Text("phi = %lld", phi);
    ImGui::Text("e = %lld", e);
    ImGui::Text("d = %lld", d);

    ImGui::Spacing();
    ImGui::Text("Public key: (%lld, %lld)", e, n);
    ImGui::Text("Private key: (%lld, %lld)", d, n);

    ImGui::Separator();
    ImGui::Text("Encrypted text:");
    ImGui::TextWrapped("%s", encryptedText.c_str());

    ImGui::Spacing();
    ImGui::Text("Decrypted text:");
    ImGui::TextWrapped("%s", decryptedText.c_str());

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Text("Status: %s", statusText.c_str());

    ImGui::End();

    ImGui::Render();
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(window);
}

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}