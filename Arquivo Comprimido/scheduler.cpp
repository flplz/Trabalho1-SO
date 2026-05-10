#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Processo {
    string id;
    int chegada;
    int cpu;

    int termino = -1;
    int primeira_execucao = -1;
    int retorno = 0;
    int espera = 0;
    int resposta = 0;
};

bool ignorarLinha(const string& linha) {
    for (char c : linha) {
        if (c == ' ' || c == '\t') continue;
        return c == '#';
    }
    return true;
}

int lerValorDepoisDoIgual(const string& linha) {
    size_t pos = linha.find('=');

    if (pos == string::npos) {
        cerr << "Erro no formato da linha: " << linha << endl;
        exit(1);
    }

    return stoi(linha.substr(pos + 1));
}

void lerArquivoEntrada(const string& nomeArquivo, vector<Processo>& processos) {
    ifstream arquivo(nomeArquivo);
    string nomeArquivoUsado = nomeArquivo;

    if (!arquivo.is_open()) {
        if (nomeArquivo.rfind("caso", 0) == 0 && nomeArquivo.find('_') == string::npos) {
            string altNome = string("caso_") + nomeArquivo.substr(4);
            arquivo.open(altNome);
            if (arquivo.is_open()) {
                nomeArquivoUsado = altNome;
            }
        }
    }

    if (!arquivo.is_open()) {
        cerr << "Erro: nao foi possivel abrir o arquivo: " << nomeArquivoUsado << endl;
        exit(1);
    }

    string linha;
    int n = 0;

    while (getline(arquivo, linha)) {
        if (ignorarLinha(linha)) {
            continue;
        }

        if (linha.find("n=") == 0) {
            n = lerValorDepoisDoIgual(linha);
        } else {
            stringstream ss(linha);

            Processo p;
            ss >> p.id >> p.chegada >> p.cpu;

            if (ss.fail()) {
                cerr << "Erro ao ler linha: " << linha << endl;
                exit(1);
            }

            processos.push_back(p);
        }
    }

    arquivo.close();

    if (n <= 0) {
        cerr << "Erro: valor de n invalido ou nao informado.\n";
        exit(1);
    }

    if ((int)processos.size() != n) {
        cerr << "Erro: numero de processos diferente de n.\n";
        cerr << "Esperado: " << n << " | Lido: " << processos.size() << endl;
        exit(1);
    }
}

void escreverSaida(
    const string& nomeArquivo,
    const vector<string>& gantt,
    const vector<Processo>& processos,
    double mediaRetorno,
    double mediaEspera,
    double mediaResposta
) {
    ofstream out(nomeArquivo);

    if (!out.is_open()) {
        cerr << "Erro: nao foi possivel criar o arquivo de saida.\n";
        exit(1);
    }

    out << "GANTT:\n";

    for (const string& linha : gantt) {
        out << linha << "\n";
    }

    out << "\nRESULTADOS:\n";
    out << "ID CHEGADA CPU TERMINO RETORNO ESPERA RESPOSTA\n";

    for (const Processo& p : processos) {
        out << p.id << " "
            << p.chegada << " "
            << p.cpu << " "
            << p.termino << " "
            << p.retorno << " "
            << p.espera << " "
            << p.resposta << "\n";
    }

    out << "\nMEDIAS:\n";
    out << fixed << setprecision(2);
    out << "RETORNO=" << mediaRetorno << "\n";
    out << "ESPERA=" << mediaEspera << "\n";
    out << "RESPOSTA=" << mediaResposta << "\n";

    out.close();
}

int main(int argc, char* argv[]) {
    if (argc != 2 && argc != 3) {
        cerr << "Uso: " << argv[0] << " entrada.txt [saida.txt]\n";
        cerr << "  Se omitir saida.txt, grava em saida.txt\n";
        return 1;
    }

    string arquivoEntrada = argv[1];
    string arquivoSaida = (argc == 3) ? string(argv[2]) : string("saida.txt");

    vector<Processo> processos;
    vector<string> gantt;

    lerArquivoEntrada(arquivoEntrada, processos);

    stable_sort(
        processos.begin(),
        processos.end(),
        [](const Processo& a, const Processo& b) { return a.chegada < b.chegada; }
    );

    int tempoAtual = 0;

    for (Processo& p : processos) {
        if (tempoAtual < p.chegada) {
            stringstream ssIdle;
            ssIdle << tempoAtual << "-" << p.chegada << " IDLE";
            gantt.push_back(ssIdle.str());
            tempoAtual = p.chegada;
        }

        p.primeira_execucao = tempoAtual;
        const int inicio = tempoAtual;
        p.termino = tempoAtual + p.cpu;

        stringstream ssBloco;
        ssBloco << inicio << "-" << p.termino << " " << p.id;
        gantt.push_back(ssBloco.str());

        tempoAtual = p.termino;
    }

    double somaRetorno = 0.0;
    double somaEspera = 0.0;
    double somaResposta = 0.0;

    for (Processo& p : processos) {
        p.retorno = p.termino - p.chegada;
        p.espera = p.retorno - p.cpu;
        p.resposta = p.primeira_execucao - p.chegada;

        somaRetorno += p.retorno;
        somaEspera += p.espera;
        somaResposta += p.resposta;
    }

    const int nProc = static_cast<int>(processos.size());
    double mediaRetorno = somaRetorno / nProc;
    double mediaEspera = somaEspera / nProc;
    double mediaResposta = somaResposta / nProc;

    escreverSaida(
        arquivoSaida,
        gantt,
        processos,
        mediaRetorno,
        mediaEspera,
        mediaResposta
    );

    return 0;
}
