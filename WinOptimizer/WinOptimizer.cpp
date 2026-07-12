#include <iostream>
#include <Windows.h>
#include <string>

void DesativarTelemetria();
void MostrarBanner();
void DesinstalarBloatware(bool avancado);
void CriarPontoRestauracao();

int main()
{
    system("color 0A");

    bool rodando = true;

    while (rodando)
    {
        system("cls");

        MostrarBanner();

        int opcao = 0;

        std::cout << "[1] Desativar Telemetria\n";
        std::cout << "[2] Sair\n";
        std::cout << "[3] Habilitar Desempenho Maximo\n";
        std::cout << "[4] Remover Bloatware (Seguro)\n";
        std::cout << "[5] Remover Bloatware (Avancado -- Conta em Risco Remove Coisas Importantes De Login Microsoft)\n";
        std::cout << "[6] Criar Ponto de Restauracao\n";
        std::cout << "Escolha uma opcao: ";

        std::cin >> opcao;

        switch (opcao)
        {
        case 1:
            std::cout << "\n[!] Executando operacao de rede...\n";
            DesativarTelemetria();
            system("pause");
            break;

        case 2:
            std::cout << "\nSaindo...\n";
            rodando = false;
            break;

        case 3:
            std::cout << "\nExecutando Desempenho Maximo...\n";
            system("powercfg -setactive 8c5e7fda-e8bf-4a96-9a85-a6e23a8c635c");
            std::cout << "[+] Plano de energia alterado com sucesso!\n";
            system("pause");
            break;

        case 4:
            DesinstalarBloatware(false); // false = grupo Seguro
            break;

        case 5:
            DesinstalarBloatware(true);  // true = grupo Avancado
            break;

        case 6:
            CriarPontoRestauracao();
            break;

        default:
            std::cout << "\nOpcao invalida. Tente novamente.\n";
            system("pause");
            break;
        }
    }

    return 0;
}

void MostrarBanner()
{
    std::cout << "#####################################################################\n";
    std::cout << "#                                                                   #\n";
    std::cout << "#   _____ _____ ________  ________ ______  ___ ______ ___________   #\n";
    std::cout << "#  |  _  |_   _|_   _|  \\/  |_   _|___  / / _ \\|  _  \\  _  | ___ \\  #\n";
    std::cout << "#  | | | | | |   | | | .  . | | |    / / / /_\\ \\ | | | | | | |_/ /  #\n";
    std::cout << "#  | | | | | |   | | | |\\/| | | |   / /  |  _  | | | | | | |    /   #\n";
    std::cout << "#  \\ \\_/ / | |  _| |_| |  | |_| |_./ /___| | | | |/ /\\ \\_/ / |\\ \\   #\n";
    std::cout << "#   \\___/  \\_/  \\___/\\_|  |_/\\___/\\_____/\\_| |_/___/  \\___/\\_| \\_|  #\n";
    std::cout << "#                                                                   #\n";
    std::cout << "#            _    _ _____ _   _______ _____  _    _ _____           #\n";
    std::cout << "#           | |  | |_   _| \\ | |  _  \\  _  || |  | /  ___|          #\n";
    std::cout << "#           | |  | | | | |  \\| | | | | | | || |  | \\ `--.           #\n";
    std::cout << "#           | |/\\| | | | | . ` | | | | | | || |/\\| |`--. \\          #\n";
    std::cout << "#           \\  /\\  /_| |_| |\\  | |/ /\\ \\_/ /\\  /\\  /\\__/ /          #\n";
    std::cout << "#            \\/  \\/ \\___/\\_| \\_/___/  \\___/  \\/  \\/\\____/           #\n";
    std::cout << "#                                                                   #\n";
    std::cout << "#                              By: Kaua                             #\n";
    std::cout << "#                                                                   #\n";
    std::cout << "#####################################################################\n";
}

void DesativarTelemetria()
{
    HKEY hKey;
    DWORD dwDisposition;
    LONG Telemetry;

    Telemetry = RegCreateKeyExA(
        HKEY_LOCAL_MACHINE,
        "SOFTWARE\\Policies\\Microsoft\\Windows\\DataCollection",
        0,
        NULL,
        REG_OPTION_NON_VOLATILE,
        KEY_WRITE,
        NULL,
        &hKey,
        &dwDisposition
    );

    if (Telemetry == ERROR_SUCCESS) {
        DWORD AllowTelemetry = 0;

        Telemetry = RegSetValueExA(
            hKey,
            "AllowTelemetry",
            0,
            REG_DWORD,
            (const BYTE*)&AllowTelemetry,
            sizeof(DWORD)
        );

        if (Telemetry == ERROR_SUCCESS) {
            std::cout << "[+] Valor gravado com sucesso! Telemetria desativada.\n";
        }
        else {
            std::cerr << "[-] Falha ao gravar no registro.\n";
        }

        RegCloseKey(hKey);
    }
    else {
        std::cerr << "[-] Falha ao acessar o Registro. Execute como Administrador!\n";
    }
}

void CriarPontoRestauracao()
{
    std::cout << "\n=========================================\n";
    std::cout << " CRIANDO PONTO DE RESTAURACAO\n";
    std::cout << "=========================================\n";
    std::cout << "[!] Isso pode levar alguns segundos, aguarde...\n\n";

    // Garante que a Restauracao do Sistema esta ativa no disco C:
    // e cria o checkpoint com o tipo MODIFY_SETTINGS (mesmo usado por instaladores)
    std::string comando =
        "powershell -Command \""
        "Enable-ComputerRestore -Drive 'C:\\'; "
        "Checkpoint-Computer -Description 'WinOptimizer_Backup' -RestorePointType 'MODIFY_SETTINGS'"
        "\"";

    int resultado = system(comando.c_str());

    if (resultado == 0) {
        std::cout << "\n[+] Ponto de restauracao criado com sucesso!\n";
    }
    else {
        std::cout << "\n[-] Falha ao criar o ponto de restauracao.\n";
        std::cout << "    Possiveis causas:\n";
        std::cout << "    - O programa nao esta rodando como Administrador\n";
        std::cout << "    - O Windows limita a criacao de pontos a 1 a cada 24h\n";
        std::cout << "      (nesse caso, o ultimo ponto criado ainda e valido)\n";
    }

    system("pause");
}

void DesinstalarBloatware(bool avancado)
{
    std::string appsSeguro[] = {
        "Clipchamp.Clipchamp",
        "MSTeams",
        "Microsoft.MicrosoftOfficeHub",
        "Microsoft.OutlookForWindows",
        "Microsoft.WindowsFeedbackHub",
        "Microsoft.GetHelp",
        "MicrosoftCorporationII.QuickAssist",
        "MicrosoftWindows.CrossDevice",
        "Microsoft.Todos",
        "Microsoft.MicrosoftStickyNotes",
        "Microsoft.ZuneMusic",
        "Microsoft.Paint",
        "Microsoft.ScreenSketch",
        "Microsoft.WindowsSoundRecorder",
        "Microsoft.WindowsAlarms"
    };

    std::string appsAvancado[] = {
        "Microsoft.BingSearch",
        "Microsoft.BingNews",
        "Microsoft.BingWeather",
        "Microsoft.StartExperiencesApp",
        "Microsoft.Copilot",
        "Microsoft.Windows.DevHome",
        "Microsoft.PowerAutomateDesktop",
        "Microsoft.GamingApp",
        "Microsoft.XboxGamingOverlay",
        "Microsoft.XboxIdentityProvider",
        "Microsoft.XboxSpeechToTextOverlay",
        "Microsoft.Xbox.TCUI",
        "Microsoft.MicrosoftSolitaireCollection",
        "Microsoft.WindowsNotepad",
        "Microsoft.YourPhone",
        "Microsoft.WindowsCamera",
         "Microsoft.Windows.Photos",
           "Microsoft.WindowsCalculator"
    };

    std::string* apps = avancado ? appsAvancado : appsSeguro;
    int quantidade = avancado
        ? sizeof(appsAvancado) / sizeof(appsAvancado[0])
        : sizeof(appsSeguro) / sizeof(appsSeguro[0]);

    std::cout << "\n=========================================\n";
    std::cout << (avancado ? " GRUPO: AVANCADO\n" : " GRUPO: SEGURO\n");
    std::cout << " APPS QUE SERAO DESINSTALADOS:\n";
    std::cout << "=========================================\n";

    for (int i = 0; i < quantidade; i++) {
        std::cout << "- " << apps[i] << "\n";
    }

    std::cout << "\nPressione qualquer tecla para iniciar a remocao (ou feche o programa para cancelar)...\n";
    system("pause");

    // Monta UMA lista PowerShell em vez de N chamadas separadas
    std::string listaPs = "@(";
    for (int i = 0; i < quantidade; i++) {
        listaPs += "'" + apps[i] + "'";
        if (i < quantidade - 1) listaPs += ",";
    }
    listaPs += ")";

    std::cout << "\n[!] Removendo pacotes, aguarde (isso  roda em uma unica sessao)...\n\n";

    std::string comando =
        "powershell -NoProfile -ExecutionPolicy Bypass -Command \""
        "$apps = " + listaPs + "; "
        "foreach ($a in $apps) { "
        "Write-Host \\\"[*] Removendo $a...\\\"; "
        "Get-AppxPackage -AllUsers *$a* | Remove-AppxPackage -AllUsers -ErrorAction SilentlyContinue "
        "}\"";

    system(comando.c_str());

    std::cout << "\n[+] Limpeza de aplicativos concluida!\n";
    system("pause");
}