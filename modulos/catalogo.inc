// Modulo logico PetControl: compilado pela unidade PetControl.cpp.
// ---------------- Catalogo de servicos ----------------
void catalogoInicial() {
    sistema.ns = 20;
    sistema.servicos[0] = Servico{1,"Consulta veterinaria",0,2,12000,false,true};
    sistema.servicos[1] = Servico{2,"Vacinacao",0,1,9000,true,true};
    sistema.servicos[2] = Servico{3,"Banho",1,2,6000,false,true};
    sistema.servicos[3] = Servico{4,"Tosa",2,3,8000,false,true};
    sistema.servicos[4] = Servico{5,"Banho e tosa",2,4,13000,false,true};
    sistema.servicos[5] = Servico{6,"Corte de unhas",2,1,2500,false,true};
    // Servicos adicionais usam a mesma agenda, cadastro, historico e relatorios.
    sistema.servicos[6] = Servico{7,"Pet-Hotel - reserva / check-in",1,2,0,false,true};
    sistema.servicos[7] = Servico{8,"DayCare - reserva / check-in",1,2,0,false,true};
    sistema.servicos[8] = Servico{9,"Atendimento clinico veterinario",0,2,0,false,true};
    sistema.servicos[9] = Servico{10,"Exame laboratorial",0,2,0,false,true};
    sistema.servicos[10] = Servico{11,"Exame de imagem",0,2,0,false,true};
    sistema.servicos[11] = Servico{12,"Exame dermatologico",0,2,0,false,true};
    sistema.servicos[12] = Servico{13,"Medicamentos e insumos",0,1,0,false,true};
    sistema.servicos[13] = Servico{14,"Taxi-Dog - transporte",2,2,0,false,true};
    sistema.servicos[14] = Servico{15,"Adestramento basico",2,2,0,false,true};
    sistema.servicos[15] = Servico{16,"Adestramento comportamental",2,2,0,false,true};
    sistema.servicos[16] = Servico{17,"Clube de Assinaturas - adesao",2,1,0,false,true};
    sistema.servicos[17] = Servico{18,"Plano de Beneficios - adesao",2,1,0,false,true};
    sistema.servicos[18] = Servico{19,"CRM - retorno e relacionamento",2,1,0,false,true};
    sistema.servicos[19] = Servico{20,"Taxi-Dog - ida e volta",2,3,0,false,true};
}
// Acrescenta os servicos da versao atual sem alterar IDs nem historicos existentes.
void completarCatalogo() {
    const Servico extras[] = {
        Servico{0,"Pet-Hotel - reserva / check-in",1,2,0,false,true},
        Servico{0,"DayCare - reserva / check-in",1,2,0,false,true},
        Servico{0,"Atendimento clinico veterinario",0,2,0,false,true},
        Servico{0,"Exame laboratorial",0,2,0,false,true},
        Servico{0,"Exame de imagem",0,2,0,false,true},
        Servico{0,"Exame dermatologico",0,2,0,false,true},
        Servico{0,"Medicamentos e insumos",0,1,0,false,true},
        Servico{0,"Taxi-Dog - transporte",2,2,0,false,true},
        Servico{0,"Adestramento basico",2,2,0,false,true},
        Servico{0,"Adestramento comportamental",2,2,0,false,true},
        Servico{0,"Clube de Assinaturas - adesao",2,1,0,false,true},
        Servico{0,"Plano de Beneficios - adesao",2,1,0,false,true},
        Servico{0,"CRM - retorno e relacionamento",2,1,0,false,true},
        Servico{0,"Taxi-Dog - ida e volta",2,3,0,false,true}
    };
    const int total = sizeof(extras) / sizeof(extras[0]);
    bool alterou = false;
    for (int e = 0; e < total && sistema.ns < MAX_SERVICOS; ++e) {
        bool existe = false;
        for (int i = 0; i < sistema.ns; ++i)
            if (sistema.servicos[i].nome == extras[e].nome) existe = true;
        if (existe) continue;
        Servico novo = extras[e];
        novo.id = sistema.ns + 1;
        sistema.servicos[sistema.ns++] = novo;
        alterou = true;
    }
    if (alterou) {
        cout << "Catalogo atualizado com servicos adicionais. Ajuste precos e duracoes no menu 12.\n";
        gravarAlteracao();
    }
}
void listarServicos(bool todos = false) {
    titulo("CATALOGO DE SERVICOS");
    for (int i = 0; i < sistema.ns; ++i) {
        const Servico& s = sistema.servicos[i]; if (!todos && !s.ativo) continue;
        cout << '#' << s.id << " | " << s.nome << " | " << s.blocos * 30 << " min | "
             << dinheiro(s.precoCentavos) << " | " << NOMES_SETORES[s.setor] << (s.ativo ? "" : " [INATIVO]") << '\n';
    }
}
int escolherServico() {
    listarServicos();
    int i = indiceServico(lerInteiro("ID do servico (0 cancela): ", 0, MAX_SERVICOS));
    if (i < 0 || !sistema.servicos[i].ativo) { cout << "Servico nao selecionado ou inativo.\n"; return -1; }
    return i;
}
void cadastrarServico() {
    if (sistema.ns == MAX_SERVICOS) { cout << "Limite de servicos atingido.\n"; return; }
    Servico s = Servico();
    s.id = sistema.ns + 1; s.ativo = true;
    s.nome = lerTexto("Nome do servico: ", 60);
    cout << "1. Veterinario\n2. Banho\n3. Estetica\n";
    s.setor = lerInteiro("Setor: ", 1, 3) - 1;
    s.blocos = lerInteiro("Duracao em blocos de 30 minutos (1 a 8): ", 1, 8);
    s.precoCentavos = lerDinheiro("Preco em reais: "); s.vacina = confirmar("Este servico registra aplicacao de vacina?");
    sistema.servicos[sistema.ns++] = s;
    cout << "Servico cadastrado com ID " << s.id << ".\n"; gravarAlteracao();
}
void menuServicos() {
    int op;
    do {
        titulo("SERVICOS");
        cout << "1. Listar catalogo\n2. Cadastrar novo servico\n3. Alterar preco e duracao\n4. Ativar / inativar\n0. Voltar\n";
        op = lerInteiro("Opcao: ", 0, 4);
        if (op == 1) listarServicos(true);
        if (op == 2) cadastrarServico();
        if (op == 3) {
            int i = escolherServico(); if (i < 0) continue;
            Servico s = sistema.servicos[i];
            s.precoCentavos = lerDinheiro("Novo preco em reais: ");
            s.blocos = lerInteiro("Nova duracao em blocos de 30 minutos (1 a 8): ", 1, 8);
            sistema.servicos[i] = s;
            cout << "Catalogo atualizado. Agendamentos existentes conservam preco e duracao.\n"; gravarAlteracao();
        }
        if (op == 4) {
            listarServicos(true);
            int i = indiceServico(lerInteiro("ID do servico (0 cancela): ", 0, MAX_SERVICOS));
            if (i < 0) continue;
            if (!confirmar("Mudar situacao do servico?")) continue;
            sistema.servicos[i].ativo = !sistema.servicos[i].ativo;
            cout << "Situacao alterada. Agendamentos existentes foram preservados.\n"; gravarAlteracao();
        }
    } while (op != 0);
}
