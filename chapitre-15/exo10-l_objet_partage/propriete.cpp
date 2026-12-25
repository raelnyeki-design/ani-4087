#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Message {
    long long t;
    int id;
    std::string action;
    long long lat;
    long long arrivee;
    int ordre;
};

int main() {
    int n;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<Message> messages;
    messages.reserve(n);

    for (int i = 0; i < n; ++i) {
        Message m;
        std::cin >> m.t >> m.id >> m.action >> m.lat;
        m.arrivee = m.t + m.lat;
        m.ordre = i;
        messages.push_back(m);
    }

    std::stable_sort(messages.begin(), messages.end(), [](const Message& a, const Message& b) {
        if (a.arrivee != b.arrivee) {
            return a.arrivee < b.arrivee;
        }
        return a.ordre < b.ordre;
    });

    int proprietaire = 0;
    int accordes = 0;
    int refuses = 0;
    int ignores = 0;

    for (const auto& m : messages) {
        std::string resultat;
        if (m.action == "PRENDRE") {
            if (proprietaire == 0) {
                proprietaire = m.id;
                resultat = "ACCORDE";
                ++accordes;
            } else {
                resultat = "REFUSE";
                ++refuses;
            }
        } else if (m.action == "LACHER") {
            if (proprietaire == m.id) {
                proprietaire = 0;
                resultat = "RENDU";
            } else {
                resultat = "IGNORE";
                ++ignores;
            }
        }
        std::cout << m.arrivee << ' ' << m.id << ' ' << m.action << ' ' << resultat << '\n';
    }

    std::cout << "ACCORDES " << accordes
              << " REFUSES " << refuses
              << " IGNORES " << ignores << '\n';
    std::cout << "PROPRIETAIRE " << proprietaire << '\n';

    return 0;
}
