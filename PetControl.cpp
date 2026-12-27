// PET CONTROL 4 - Programacao Estruturada em C++11
// Evolucao de PetControl3.cpp. Consulte LEIA-ME.md para executar e apresentar.
// Organizacao: structs + vetores de registros + matrizes + funcoes livres.
#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <ctime>
#include <cstdio>
#include <cerrno>
#include <climits>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using namespace std;

const int MAX_TUTORES = 100, MAX_ANIMAIS = 100, MAX_SERVICOS = 20;
const int MAX_AGENDAMENTOS = 1000, MAX_ATENDIMENTOS = 2000;
const int HORARIOS = 20, SETORES = 3; // 08:00 a 18:00, blocos de 30 minutos.
const int AGENDADO = 0, CONCLUIDO = 1, CANCELADO = 2;
const string NOMES_SETORES[SETORES] = {"Veterinario", "Banho", "Estetica"};
const string STATUS[3] = {"Agendado", "Concluido", "Cancelado"};

struct Data { int dia, mes, ano; };
struct Tutor {
    int id;
    string nome, telefone, email;
    bool ativo;
};
struct Animal {
    int id, tutorId;
    string nome, especie, raca;
    int idade;
    bool ativo;
};
struct Servico {
    int id;
    string nome;
    int setor, blocos, precoCentavos;
    bool vacina, ativo;
};
struct Agendamento {
    int id, animalId, tutorId, servicoId;
    Data data;
    int inicio, blocos, setor, precoCentavos, status;
    string observacao;
    // Duracao, setor, tutor e preco sao copiados no agendamento (historico).
};
struct Atendimento {
    int id, animalId, tutorId, servicoId, agendamentoId;
    Data data;
    int valorCentavos;
    string descricao, vacinaAplicada;
    Data proximaDose; // {0,0,0}: nao informada. Nao inventa calendario vacinal.
};
struct Sistema {
    Tutor tutores[MAX_TUTORES];
    Animal animais[MAX_ANIMAIS];
    Servico servicos[MAX_SERVICOS];
    Agendamento agendamentos[MAX_AGENDAMENTOS];
    Atendimento atendimentos[MAX_ATENDIMENTOS];
    int nt, na, ns, ng, nh;
};
struct FimEntrada {};

Sistema sistema; // Global: inicializada com zeros. Vetores fixos de registros.
string arquivoDados = "dados_petcontrol.txt";
bool alterado = false;

// ---------------- Validacao e entrada de dados ----------------
string aparar(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    return s.substr(a, s.find_last_not_of(" \t\r\n") - a + 1);
}
bool textoValido(const string& s, size_t limite, bool vazio = false) {
    if ((!vazio && aparar(s).empty()) || s.size() > limite) return false;
    for (size_t i = 0; i < s.size(); ++i)
        if (static_cast<unsigned char>(s[i]) < 32) return false;
    return true;
}
string lerLinha(const string& mensagem) {
    cout << mensagem;
    string s;
    if (!getline(cin, s)) throw FimEntrada();
    return aparar(s);
}
string lerTexto(const string& mensagem, size_t limite = 80, bool vazio = false) {
    while (true) {
        string s = lerLinha(mensagem);
        if (textoValido(s, limite, vazio)) return s;
        cout << "Informe um texto " << (vazio ? "de ate " : "nao vazio de ate ")
             << limite << " bytes, sem caracteres de controle.\n";
    }
}
bool inteiro(const string& s, int& n) {
    istringstream in(s);
    if (!(in >> n)) return false;
    in >> ws;
    return in.eof();
}
int lerInteiro(const string& mensagem, int menor, int maior) {
    while (true) {
        int n = 0;
        if (inteiro(lerLinha(mensagem), n) && n >= menor && n <= maior) return n;
        cout << "Entrada invalida. Digite um inteiro entre " << menor << " e " << maior << ".\n";
    }
}
bool confirmar(const string& mensagem) {
    return lerInteiro(mensagem + " (1 = sim, 0 = nao): ", 0, 1) == 1;
}
bool bissexto(int ano) { return ano % 400 == 0 || (ano % 4 == 0 && ano % 100 != 0); }
bool dataVazia(Data d) { return d.dia == 0 && d.mes == 0 && d.ano == 0; }
bool dataValida(Data d) {
    const int dias[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (d.ano < 1900 || d.ano > 2100 || d.mes < 1 || d.mes > 12) return false;
    int limite = dias[d.mes - 1] + (d.mes == 2 && bissexto(d.ano) ? 1 : 0);
    return d.dia >= 1 && d.dia <= limite;
}
int chave(Data d) { return d.ano * 10000 + d.mes * 100 + d.dia; }
Data hoje() {
    time_t agora = time(NULL);
    tm local = *localtime(&agora);
    return Data{local.tm_mday, local.tm_mon + 1, local.tm_year + 1900};
}
Data deslocarDia(int dias) {
    time_t agora = time(NULL);
    tm local = *localtime(&agora);
    local.tm_hour = 12; local.tm_min = 0; local.tm_sec = 0;
    local.tm_mday += dias; local.tm_isdst = -1;
    mktime(&local);
    return Data{local.tm_mday, local.tm_mon + 1, local.tm_year + 1900};
}
string formatarData(Data d) {
    if (dataVazia(d)) return "Nao informada";
    ostringstream out;
    out << setfill('0') << setw(2) << d.dia << '/' << setw(2) << d.mes << '/' << setw(4) << d.ano;
    return out.str();
}
Data lerData(const string& mensagem, bool opcional = false) {
    while (true) {
        string s = lerLinha(mensagem);
        if (opcional && s == "0") return Data{0,0,0};
        Data d = {0,0,0};
        bool formato = s.size() == 10 && s[2] == '/' && s[5] == '/';
        if (formato) {
            for (int i = 0; i < 10; ++i)
                if (i != 2 && i != 5 && (s[i] < '0' || s[i] > '9')) formato = false;
        }
        if (formato && inteiro(s.substr(0,2), d.dia) && inteiro(s.substr(3,2), d.mes)
            && inteiro(s.substr(6,4), d.ano) && dataValida(d)) return d;
        cout << "Data invalida. Use DD/MM/AAAA (1900 a 2100).\n";
    }
}
string horario(int bloco) {
    int minutos = 8 * 60 + bloco * 30;
    ostringstream out;
    out << setfill('0') << setw(2) << minutos / 60 << ':' << setw(2) << minutos % 60;
    return out.str();
}
int lerHorario() {
    while (true) {
        string s = lerLinha("Horario inicial (HH:MM, de 08:00 a 17:30): ");
        if (s.size() == 5 && s[2] == ':' && s[0] >= '0' && s[0] <= '9'
            && s[1] >= '0' && s[1] <= '9' && s[3] >= '0' && s[3] <= '9'
            && s[4] >= '0' && s[4] <= '9') {
            int h = 0, m = 0;
            inteiro(s.substr(0,2), h); inteiro(s.substr(3,2), m);
            if (h >= 8 && h < 18 && (m == 0 || m == 30)) return (h - 8) * 2 + m / 30;
        }
        cout << "Horario invalido. Os intervalos sao de 30 minutos.\n";
    }
}
string dinheiro(long long centavos) {
    ostringstream out;
    out << "R$ " << centavos / 100 << ',' << setfill('0') << setw(2) << centavos % 100;
    return out.str();
}
string numeroTexto(int n) {
    ostringstream out;
    out << n;
    return out.str(); // Compativel tambem com MinGW antigo, sem std::to_string.
}
int lerDinheiro(const string& mensagem) {
    while (true) {
        string s = lerLinha(mensagem);
        size_t p = s.find_first_of(",.");
        string reais = s.substr(0,p), cents = p == string::npos ? "" : s.substr(p + 1);
        bool ok = !reais.empty() && reais.size() <= 5 && cents.size() <= 2;
        if (p != string::npos && cents.empty()) ok = false;
        for (size_t i = 0; i < reais.size(); ++i) if (reais[i] < '0' || reais[i] > '9') ok = false;
        for (size_t i = 0; i < cents.size(); ++i) if (cents[i] < '0' || cents[i] > '9') ok = false;
        if (ok) {
            int r = 0, c = 0;
            inteiro(reais, r);
            if (!cents.empty()) inteiro(cents, c);
            if (cents.size() == 1) c *= 10;
            return r * 100 + c;
        }
        cout << "Valor invalido. Exemplo: 80,50; limite: 99999,99.\n";
    }
}
string lerTelefone() {
    while (true) {
        string s = lerTexto("Telefone com DDD: ", 25);
        int digitos = 0; bool ok = true;
        for (size_t i = 0; i < s.size(); ++i) {
            if (s[i] >= '0' && s[i] <= '9') ++digitos;
            else if (string(" +()-").find(s[i]) == string::npos) ok = false;
        }
        if (ok && digitos >= 10 && digitos <= 13) return s;
        cout << "Informe de 10 a 13 digitos, incluindo o DDD.\n";
    }
}
string lerEmail() {
    while (true) {
        string s = lerTexto("E-mail (Enter para deixar vazio): ", 100, true);
        size_t a = s.find('@'), p = a == string::npos ? string::npos : s.find('.', a + 1);
        if (s.empty() || (a != string::npos && a > 0 && p != string::npos && p > a + 1
            && p + 1 < s.size() && s.find('@', a + 1) == string::npos && s.find(' ') == string::npos)) return s;
        cout << "Formato de e-mail invalido.\n";
    }
}
void titulo(const string& texto) {
    cout << "\n" << string(78, '=') << "\n  " << texto << "\n" << string(78, '=') << '\n';
}

// IDs sao sequenciais e nunca reutilizados. A exclusao e logica: ativo = false.
int indiceTutor(int id) { return id > 0 && id <= sistema.nt ? id - 1 : -1; }
int indiceAnimal(int id) { return id > 0 && id <= sistema.na ? id - 1 : -1; }
int indiceServico(int id) { return id > 0 && id <= sistema.ns ? id - 1 : -1; }
string nomeTutor(int id) { int i = indiceTutor(id); return i < 0 ? "Nao encontrado" : sistema.tutores[i].nome; }
string nomeAnimal(int id) { int i = indiceAnimal(id); return i < 0 ? "Nao encontrado" : sistema.animais[i].nome; }
string nomeServico(int id) { int i = indiceServico(id); return i < 0 ? "Nao encontrado" : sistema.servicos[i].nome; }

// ---------------- Arquivo de texto versionado ----------------
// Cada campo ocupa uma linha. getline conserva espacos e acentos dos textos.
void gravarData(ostream& out, Data d) { out << d.dia << '\n' << d.mes << '\n' << d.ano << '\n'; }
bool salvar() {
    string temporario = arquivoDados + ".tmp";
    ofstream out(temporario.c_str(), ios::trunc);
    if (!out) return false;
    out << "PETCONTROL_4_V1\n" << sistema.nt << '\n' << sistema.na << '\n'
        << sistema.ns << '\n' << sistema.ng << '\n' << sistema.nh << '\n';
    for (int i = 0; i < sistema.nt; ++i) {
        const Tutor& t = sistema.tutores[i];
        out << t.id << '\n' << t.nome << '\n' << t.telefone << '\n' << t.email << '\n' << t.ativo << '\n';
    }
    for (int i = 0; i < sistema.na; ++i) {
        const Animal& a = sistema.animais[i];
        out << a.id << '\n' << a.tutorId << '\n' << a.nome << '\n' << a.especie << '\n'
            << a.raca << '\n' << a.idade << '\n' << a.ativo << '\n';
    }
    for (int i = 0; i < sistema.ns; ++i) {
        const Servico& s = sistema.servicos[i];
        out << s.id << '\n' << s.nome << '\n' << s.setor << '\n' << s.blocos << '\n'
            << s.precoCentavos << '\n' << s.vacina << '\n' << s.ativo << '\n';
    }
    for (int i = 0; i < sistema.ng; ++i) {
        const Agendamento& a = sistema.agendamentos[i];
        out << a.id << '\n' << a.animalId << '\n' << a.tutorId << '\n' << a.servicoId << '\n';
        gravarData(out, a.data);
        out << a.inicio << '\n' << a.blocos << '\n' << a.setor << '\n' << a.precoCentavos
            << '\n' << a.status << '\n' << a.observacao << '\n';
    }
    for (int i = 0; i < sistema.nh; ++i) {
        const Atendimento& a = sistema.atendimentos[i];
        out << a.id << '\n' << a.animalId << '\n' << a.tutorId << '\n' << a.servicoId << '\n' << a.agendamentoId << '\n';
        gravarData(out, a.data);
        out << a.valorCentavos << '\n' << a.descricao << '\n' << a.vacinaAplicada << '\n';
        gravarData(out, a.proximaDose);
    }
    out << "FIM\n";
    out.flush();
    bool ok = out.good();
    out.close();
    if (!ok || out.fail()) return false;
    // O arquivo anterior so e substituido depois da gravacao completa.
#ifdef _WIN32
    if (!MoveFileExA(temporario.c_str(), arquivoDados.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return false;
#else
    if (rename(temporario.c_str(), arquivoDados.c_str()) != 0) return false;
#endif
    alterado = false;
    return true;
}
void gravarAlteracao() {
    alterado = true;
    if (salvar()) cout << "Dados salvos.\n";
    else cout << "ATENCAO: nao foi possivel salvar. Dados apenas na memoria; tente a opcao 14 antes de sair.\n";
}
string campo(istream& in, size_t limite = 500, bool vazio = false) {
    string s;
    if (!getline(in, s)) throw runtime_error("Arquivo incompleto.");
    if (!s.empty() && s.back() == '\r') s.pop_back();
    if (!textoValido(s, limite, vazio)) throw runtime_error("Texto invalido no arquivo.");
    return s;
}
int numero(istream& in, int menor, int maior) {
    int n = 0;
    if (!inteiro(campo(in, 20), n) || n < menor || n > maior) throw runtime_error("Numero invalido no arquivo.");
    return n;
}
Data dataArquivo(istream& in, bool vazia = false) {
    Data d;
    d.dia = numero(in, 0, 31); d.mes = numero(in, 0, 12); d.ano = numero(in, 0, 2100);
    if (!dataValida(d) && !(vazia && dataVazia(d))) throw runtime_error("Data invalida no arquivo.");
    return d;
}
bool sobrepoe(int inicio1, int blocos1, int inicio2, int blocos2) {
    return inicio1 < inicio2 + blocos2 && inicio2 < inicio1 + blocos1;
}
bool carregar() {
    errno = 0;
    ifstream in(arquivoDados.c_str());
    if (!in) {
        if (errno == ENOENT) return false;
        throw runtime_error("Nao foi possivel abrir o arquivo de dados.");
    }
    static Sistema s; // Leitura temporaria: so substitui o sistema ao validar tudo.
    if (campo(in) != "PETCONTROL_4_V1") throw runtime_error("Formato de arquivo desconhecido.");
    s.nt = numero(in, 0, MAX_TUTORES); s.na = numero(in, 0, MAX_ANIMAIS);
    s.ns = numero(in, 6, MAX_SERVICOS); s.ng = numero(in, 0, MAX_AGENDAMENTOS); s.nh = numero(in, 0, MAX_ATENDIMENTOS);
    for (int i = 0; i < s.nt; ++i) {
        Tutor& t = s.tutores[i];
        t.id = numero(in, i + 1, i + 1); t.nome = campo(in, 80); t.telefone = campo(in, 25);
        t.email = campo(in, 100, true); t.ativo = numero(in, 0, 1) != 0;
    }
    for (int i = 0; i < s.na; ++i) {
        Animal& a = s.animais[i];
        a.id = numero(in, i + 1, i + 1); a.tutorId = numero(in, 1, s.nt);
        a.nome = campo(in, 80); a.especie = campo(in, 40); a.raca = campo(in, 60);
        a.idade = numero(in, 0, 100); a.ativo = numero(in, 0, 1) != 0;
        if (a.ativo && !s.tutores[a.tutorId - 1].ativo) throw runtime_error("Animal ativo sem tutor ativo.");
    }
    for (int i = 0; i < s.ns; ++i) {
        Servico& v = s.servicos[i];
        v.id = numero(in, i + 1, i + 1); v.nome = campo(in, 60); v.setor = numero(in, 0, SETORES - 1);
        v.blocos = numero(in, 1, 8); v.precoCentavos = numero(in, 0, 9999999);
        v.vacina = numero(in, 0, 1) != 0; v.ativo = numero(in, 0, 1) != 0;
        if ((i == 0 && v.vacina) || (i == 1 && !v.vacina)) throw runtime_error("Catalogo padrao inconsistente.");
    }
    for (int i = 0; i < s.ng; ++i) {
        Agendamento& a = s.agendamentos[i];
        a.id = numero(in, i + 1, i + 1); a.animalId = numero(in, 1, s.na);
        a.tutorId = numero(in, 1, s.nt); a.servicoId = numero(in, 1, s.ns); a.data = dataArquivo(in);
        a.inicio = numero(in, 0, HORARIOS - 1); a.blocos = numero(in, 1, 8); a.setor = numero(in, 0, SETORES - 1);
        a.precoCentavos = numero(in, 0, 9999999); a.status = numero(in, 0, 2); a.observacao = campo(in, 300, true);
        if (a.inicio + a.blocos > HORARIOS) throw runtime_error("Agendamento fora do expediente.");
        if (a.status == AGENDADO && (!s.animais[a.animalId - 1].ativo || !s.tutores[a.tutorId - 1].ativo))
            throw runtime_error("Agendamento com cadastro inativo.");
        for (int j = 0; j < i; ++j) {
            const Agendamento& b = s.agendamentos[j];
            if (a.status != CANCELADO && b.status != CANCELADO && chave(a.data) == chave(b.data)
                && (a.setor == b.setor || a.animalId == b.animalId) && sobrepoe(a.inicio,a.blocos,b.inicio,b.blocos))
                throw runtime_error("Agendamentos com conflito no arquivo.");
        }
    }
    int vinculos[MAX_AGENDAMENTOS] = {};
    for (int i = 0; i < s.nh; ++i) {
        Atendimento& a = s.atendimentos[i];
        a.id = numero(in, i + 1, i + 1); a.animalId = numero(in, 1, s.na); a.tutorId = numero(in, 1, s.nt);
        a.servicoId = numero(in, 1, s.ns); a.agendamentoId = numero(in, 0, s.ng); a.data = dataArquivo(in);
        a.valorCentavos = numero(in, 0, 9999999); a.descricao = campo(in, 500); a.vacinaAplicada = campo(in, 80, true);
        a.proximaDose = dataArquivo(in, true);
        if ((!dataVazia(a.proximaDose) && chave(a.proximaDose) < chave(a.data))
            || (s.servicos[a.servicoId - 1].vacina != !a.vacinaAplicada.empty())
            || (a.vacinaAplicada.empty() && !dataVazia(a.proximaDose))) throw runtime_error("Registro vacinal inconsistente.");
        if (a.agendamentoId) {
            const Agendamento& g = s.agendamentos[a.agendamentoId - 1];
            if (++vinculos[a.agendamentoId - 1] != 1 || g.status != CONCLUIDO || g.animalId != a.animalId
                || g.tutorId != a.tutorId || g.servicoId != a.servicoId || chave(g.data) != chave(a.data)
                || g.precoCentavos != a.valorCentavos) throw runtime_error("Historico inconsistente com a agenda.");
        }
    }
    for (int i = 0; i < s.ng; ++i)
        if (s.agendamentos[i].status == CONCLUIDO && vinculos[i] != 1) throw runtime_error("Agendamento concluido sem historico.");
    if (campo(in) != "FIM") throw runtime_error("Fim do arquivo ausente.");
    string extra;
    while (getline(in, extra)) if (!aparar(extra).empty()) throw runtime_error("Conteudo extra no arquivo.");
    sistema = s;
    return true;
}

#include "modulos/cadastros.inc"
#include "modulos/catalogo.inc"
#include "modulos/agenda.inc"
#include "modulos/historico_relatorios.inc"
#include "modulos/relatorios.inc"
#include "modulos/aplicacao.inc"
