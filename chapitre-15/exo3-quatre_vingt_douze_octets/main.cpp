
#include <iostream>
#include <string>
#include <cstdint>

using namespace std;

struct TypeInfo {
    uint64_t taille;
    uint64_t alignement;
};

TypeInfo obtenirType(const string& type) {
    if (type == "U8" || type == "BOOL") {
        return {1, 1};
    }
    if (type == "U16") {
        return {2, 2};
    }
    if (type == "U32" || type == "F32") {
        return {4, 4};
    }
    if (type == "F64") {
        return {8, 8};
    }
    if (type == "VEC3") {
        return {12, 4};
    }
    if (type == "QUAT") {
        return {16, 4};
    }
    if (type == "POSE") {
        return {28, 4};
    }

    return {0, 1};
}

uint64_t aligner(uint64_t position, uint64_t alignement) {
    return ((position + alignement - 1) / alignement) * alignement;
}

int main() {
    int K;
    cin >> K;

    uint64_t position = 0;
    uint64_t brut = 0;
    uint64_t plusGrandAlignement = 1;

    for (int i = 1; i <= K; i++) {
        string nomType;
        cin >> nomType;

        TypeInfo info = obtenirType(nomType);

        position = aligner(position, info.alignement);

        cout << i << " " << nomType << " " << position << "\n";

        position += info.taille;
        brut += info.taille;

        if (info.alignement > plusGrandAlignement) {
            plusGrandAlignement = info.alignement;
        }
    }

    uint64_t structure = 0;

    if (K > 0) {
        structure = aligner(position, plusGrandAlignement);
    }

    uint64_t datagramme = structure + 28;

    cout << "BRUT " << brut << "\n";
    cout << "STRUCTURE " << structure << "\n";
    cout << "DATAGRAMME " << datagramme << "\n";

    int L;
    cin >> L;

    for (int i = 0; i < L; i++) {
        uint64_t P, H;
        cin >> P >> H;

        uint64_t o = structure * P * H;
        uint64_t koDixieme = (o * 10 + 512) / 1024;

        cout << P << " " << H << " " << o << " "
             << koDixieme / 10 << "."
             << koDixieme % 10 << "\n";
    }

    return 0;
}
