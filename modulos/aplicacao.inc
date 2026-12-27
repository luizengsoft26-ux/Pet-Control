// Modulo logico PetControl: compilado pela unidade PetControl.cpp.
void criarDemonstracao() {
    sistema.nt = 2; sistema.na = 3;
    sistema.tutores[0] = Tutor{1,"Ana Souza (ficticia)","(75) 90000-0001","ana@example.com",true};
    sistema.tutores[1] = Tutor{2,"Bruno Lima (ficticio)","(75) 90000-0002","bruno@example.com",true};
    sistema.animais[0] = Animal{1,1,"Rex","Cachorro","SRD",3,true};
    sistema.animais[1] = Animal{2,1,"Luna","Gato","SRD",2,true};
    sistema.animais[2] = Animal{3,2,"Mel","Cachorro","Poodle",5,true};
    sistema.ng = 3; sistema.nh = 2;
    sistema.agendamentos[0] = Agendamento{1,1,1,1,deslocarDia(1),2,2,0,12000,AGENDADO,"Consulta de demonstracao"};
    sistema.agendamentos[1] = Agendamento{2,3,2,3,deslocarDia(1),2,2,1,6000,AGENDADO,"Banho de demonstracao"};
    sistema.agendamentos[2] = Agendamento{3,2,1,1,deslocarDia(-1),2,2,0,12000,AGENDADO,"Atendimento realizado ontem; concluir durante a apresentacao"};
    sistema.atendimentos[0] = Atendimento{1,1,1,1,0,deslocarDia(-2),12000,"Consulta de rotina ficticia.","",Data{0,0,0}};
    sistema.atendimentos[1] = Atendimento{2,2,1,2,0,deslocarDia(-1),9000,"Aplicacao ficticia para demonstrar o historico.","Vacina demonstrativa",deslocarDia(30)};
    alterado = true;
}
void painel() {
    int tutores = 0, animais = 0, pendentes = 0;
    for (int i = 0; i < sistema.nt; ++i) if (sistema.tutores[i].ativo) ++tutores;
    for (int i = 0; i < sistema.na; ++i) if (sistema.animais[i].ativo) ++animais;
    for (int i = 0; i < sistema.ng; ++i) if (sistema.agendamentos[i].status == AGENDADO) ++pendentes;
    titulo("PET CONTROL 4 | CLINICA VETERINARIA E PET SHOP");
    cout << "Hoje: " << formatarData(hoje()) << " | Tutores: " << tutores << " | Animais: " << animais
         << " | Agendamentos pendentes: " << pendentes << "\nArquivo: " << arquivoDados
         << (alterado ? " [ALTERACOES NAO SALVAS]" : "") << '\n';
}
void menuPrincipal() {
    while (true) {
        painel();
        cout << "\n 1. Cadastrar animal                10. Clientes / tutores\n"
             << " 2. Listar animais                  11. Agenda de consultas e servicos\n"
             << " 3. Buscar animal                   12. Catalogo de servicos\n"
             << " 4. Alterar animal                  13. Relatorio anual\n"
             << " 5. Inativar animal                 14. Salvar dados\n"
             << " 6. Registrar consulta realizada\n 7. Registrar vacina aplicada\n"
             << " 8. Consultar historico\n 9. Acompanhar vacinas                0. Salvar e sair\n";
        int op = lerInteiro("\nEscolha uma opcao: ", 0, 14);
        switch (op) {
            case 1: cadastrarAnimal(); break; case 2: listarAnimais(); break; case 3: buscarAnimal(); break;
            case 4: alterarAnimal(); break; case 5: excluirAnimal(); break; case 6: registrarConsulta(); break;
            case 7: registrarVacina(); break; case 8: consultarHistorico(); break; case 9: listarVacinasPendentes(); break;
            case 10: menuTutores(); break; case 11: menuAgenda(); break; case 12: menuServicos(); break;
            case 13: relatorio(); break;
            case 14: if (salvar()) cout << "Dados salvos.\n"; else cout << "Falha ao salvar. Confira permissao e espaco na pasta.\n"; break;
            case 0:
                if (alterado && !salvar()) { cout << "Falha ao salvar. O sistema continua aberto para nova tentativa.\n"; break; }
                cout << "Sistema encerrado. Ate logo!\n"; return;
        }
    }
}
int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); SetConsoleCP(CP_UTF8);
    SetConsoleTitleA("Pet Control 4 - Gestao de Pet Shop");
#endif
    bool demo = false;
    if (argc == 2 && string(argv[1]) == "--demo") { demo = true; arquivoDados = "dados_demo.txt"; }
    else if (argc != 1) { cout << "Uso: PetControl.exe [--demo]\n"; return 1; }
    try {
        if (!carregar()) {
            catalogoInicial();
            if (demo) criarDemonstracao();
            alterado = true;
            if (!salvar()) { cerr << "Nao foi possivel criar os dados. Execute em uma pasta com permissao de escrita.\n"; return 1; }
        }
    } catch (const exception& e) {
        cerr << "Falha ao carregar " << arquivoDados << ": " << e.what()
             << "\nO arquivo foi preservado. Confira o LEIA-ME antes de tentar novamente.\n"; return 1;
    }
    completarCatalogo();
    if (demo) cout << "MODO DEMONSTRACAO: dados ficticios, separados do cadastro principal.\n";
    try { menuPrincipal(); }
    catch (const FimEntrada&) {
        cout << "\nEntrada encerrada. Formulario incompleto descartado.\n";
        if (alterado && !salvar()) { cerr << "Falha ao salvar alteracoes pendentes.\n"; return 1; }
    }
    return 0;
}
