// Modulo logico PetControl: compilado pela unidade PetControl.cpp.
// ---------------- Agenda: uso pratico de MATRIZ ----------------
// Cada linha e um horario; cada coluna e um setor. Zero = livre, ID = ocupado.
// A mesma matriz exibida na tela e consultada para impedir conflitos reais.
void montarAgenda(Data dia, int agenda[HORARIOS][SETORES], int ignorarId = 0) {
    for (int h = 0; h < HORARIOS; ++h)
        for (int s = 0; s < SETORES; ++s) agenda[h][s] = 0;
    for (int i = 0; i < sistema.ng; ++i) {
        const Agendamento& a = sistema.agendamentos[i];
        if (a.id == ignorarId || a.status == CANCELADO || chave(a.data) != chave(dia)) continue;
        for (int h = a.inicio; h < a.inicio + a.blocos; ++h) agenda[h][a.setor] = a.id;
    }
}
bool disponivel(const Agendamento& novo, int ignorarId = 0) {
    if (novo.inicio + novo.blocos > HORARIOS) { cout << "O servico ultrapassa o fechamento as 18:00.\n"; return false; }
    int agenda[HORARIOS][SETORES];
    montarAgenda(novo.data, agenda, ignorarId);
    for (int h = novo.inicio; h < novo.inicio + novo.blocos; ++h)
        if (agenda[h][novo.setor] != 0) { cout << "Conflito: setor ocupado pelo agendamento #" << agenda[h][novo.setor] << ".\n"; return false; }
    for (int i = 0; i < sistema.ng; ++i) {
        const Agendamento& a = sistema.agendamentos[i];
        if (a.id != ignorarId && a.status != CANCELADO && a.animalId == novo.animalId && chave(a.data) == chave(novo.data)
            && sobrepoe(a.inicio, a.blocos, novo.inicio, novo.blocos)) {
            cout << "Conflito: animal ja possui outro servico nesse intervalo.\n"; return false;
        }
    }
    return true;
}
bool inicioNoPassado(Data d, int inicio) {
    if (chave(d) != chave(hoje())) return chave(d) < chave(hoje());
    time_t agora = time(NULL); tm local = *localtime(&agora);
    return 8 * 60 + inicio * 30 < local.tm_hour * 60 + local.tm_min;
}
void mostrarAgendamento(const Agendamento& a) {
    cout << '#' << a.id << " | " << formatarData(a.data) << ' ' << horario(a.inicio) << '-' << horario(a.inicio + a.blocos)
         << " | " << STATUS[a.status] << " | " << NOMES_SETORES[a.setor] << '\n'
         << "   " << nomeAnimal(a.animalId) << " (#" << a.animalId << ") | " << nomeServico(a.servicoId)
         << " | " << dinheiro(a.precoCentavos) << " | Tutor: " << nomeTutor(a.tutorId) << '\n';
    if (!a.observacao.empty()) cout << "   Obs.: " << a.observacao << '\n';
}
void listarAgendamentos(Data filtro = Data{0,0,0}) {
    int ordem[MAX_AGENDAMENTOS], n = 0;
    for (int i = 0; i < sistema.ng; ++i)
        if (dataVazia(filtro) || chave(sistema.agendamentos[i].data) == chave(filtro)) ordem[n++] = i;
    // Ordenacao por insercao: mostra data/hora em ordem sem mover os registros.
    for (int i = 1; i < n; ++i) {
        int atual = ordem[i], j = i - 1;
        while (j >= 0) {
            const Agendamento& a = sistema.agendamentos[ordem[j]];
            const Agendamento& b = sistema.agendamentos[atual];
            if (chave(a.data) < chave(b.data) || (chave(a.data) == chave(b.data) && a.inicio <= b.inicio)) break;
            ordem[j + 1] = ordem[j]; --j;
        }
        ordem[j + 1] = atual;
    }
    for (int i = 0; i < n; ++i) mostrarAgendamento(sistema.agendamentos[ordem[i]]);
    if (!n) cout << "Nenhum agendamento encontrado.\n";
}
void exibirAgenda() {
    Data d = lerData("Data da agenda (DD/MM/AAAA): ");
    titulo("AGENDA DE " + formatarData(d));
    int agenda[HORARIOS][SETORES]; montarAgenda(d, agenda);
    cout << left << setw(10) << "Horario";
    for (int s = 0; s < SETORES; ++s) cout << setw(20) << NOMES_SETORES[s];
    cout << '\n' << string(70, '-') << '\n';
    for (int h = 0; h < HORARIOS; ++h) {
        cout << left << setw(10) << horario(h);
        for (int s = 0; s < SETORES; ++s)
            cout << setw(20) << (agenda[h][s] == 0 ? "Livre" : "#" + numeroTexto(agenda[h][s]));
        cout << '\n';
    }
    cout << right << "\nLegenda: #ID ocupa todo o intervalo do servico. Cancelados liberam vagas.\n";
    listarAgendamentos(d);
}
void agendar() {
    if (sistema.ng == MAX_AGENDAMENTOS) { cout << "Limite de agendamentos atingido.\n"; return; }
    titulo("NOVO AGENDAMENTO"); listarAnimais();
    int a = escolherAnimal(); if (a < 0) return;
    int s = escolherServico(); if (s < 0) return;
    Agendamento g = Agendamento();
    g.id = sistema.ng + 1; g.animalId = sistema.animais[a].id; g.tutorId = sistema.animais[a].tutorId;
    const Servico& v = sistema.servicos[s];
    g.servicoId = v.id; g.blocos = v.blocos; g.setor = v.setor; g.precoCentavos = v.precoCentavos; g.status = AGENDADO;
    g.data = lerData("Data (DD/MM/AAAA): "); g.inicio = lerHorario();
    if (inicioNoPassado(g.data, g.inicio)) { cout << "Nao e permitido agendar no passado.\n"; return; }
    if (!disponivel(g)) return;
    g.observacao = lerTexto("Observacao (Enter para nenhuma): ", 300, true);
    mostrarAgendamento(g); if (!confirmar("Confirmar agendamento?")) return;
    sistema.agendamentos[sistema.ng++] = g;
    cout << "Agendamento criado com ID " << g.id << ".\n"; gravarAlteracao();
}
int escolherAgendamento() {
    int id = lerInteiro("ID do agendamento (0 cancela): ", 0, MAX_AGENDAMENTOS);
    if (id < 1 || id > sistema.ng) { cout << "Agendamento nao encontrado.\n"; return -1; }
    if (sistema.agendamentos[id - 1].status != AGENDADO) { cout << "Apenas agendamentos pendentes podem ser alterados.\n"; return -1; }
    return id - 1;
}
void reagendar() {
    int i = escolherAgendamento(); if (i < 0) return;
    Agendamento g = sistema.agendamentos[i];
    g.data = lerData("Nova data (DD/MM/AAAA): "); g.inicio = lerHorario();
    if (inicioNoPassado(g.data, g.inicio)) { cout << "Nao e permitido agendar no passado.\n"; return; }
    if (!disponivel(g, g.id)) return;
    mostrarAgendamento(g); if (!confirmar("Confirmar reagendamento?")) return;
    sistema.agendamentos[i] = g; cout << "Agendamento atualizado.\n"; gravarAlteracao();
}
void cancelarAgendamento() {
    int i = escolherAgendamento(); if (i < 0) return;
    mostrarAgendamento(sistema.agendamentos[i]);
    if (!confirmar("Cancelar este agendamento?")) return;
    sistema.agendamentos[i].status = CANCELADO;
    cout << "Agendamento cancelado. Horario liberado.\n"; gravarAlteracao();
}
