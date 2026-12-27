// Modulo logico PetControl: compilado pela unidade PetControl.cpp.
// Segunda aplicacao de matriz: quantidade de atendimentos por servico e mes.
void relatorio() {
    titulo("RELATORIO ANUAL DE ATENDIMENTOS");
    int ano = lerInteiro("Ano: ", 1900, 2100);
    int quantidade[MAX_SERVICOS][12] = {};
    long long valores[MAX_SERVICOS][12] = {};
    for (int i = 0; i < sistema.nh; ++i) {
        const Atendimento& a = sistema.atendimentos[i];
        if (a.data.ano != ano) continue;
        ++quantidade[a.servicoId - 1][a.data.mes - 1];
        valores[a.servicoId - 1][a.data.mes - 1] += a.valorCentavos;
    }
    cout << "Contagem por servico x mes (apenas atendimentos realizados).\n" << left << setw(5) << "ID";
    for (int m = 1; m <= 12; ++m) cout << right << setw(4) << m;
    cout << setw(7) << "Total" << '\n';
    long long totalGeral = 0; int qtdGeral = 0;
    for (int s = 0; s < sistema.ns; ++s) {
        int qtd = 0; long long total = 0;
        cout << left << setw(5) << sistema.servicos[s].id;
        for (int m = 0; m < 12; ++m) {
            cout << right << setw(4) << quantidade[s][m]; qtd += quantidade[s][m]; total += valores[s][m];
        }
        cout << setw(7) << qtd << "\n     " << sistema.servicos[s].nome << " | Valor registrado: " << dinheiro(total) << '\n';
        totalGeral += total; qtdGeral += qtd;
    }
    cout << "\nAtendimentos no ano: " << qtdGeral << " | Valor total registrado: " << dinheiro(totalGeral)
         << "\nValores de servicos realizados; nao ha controle de pagamentos ou caixa.\n";
}
