#include <stdio.h>
#include <iostream>
#include <string>

using namespace std;

struct conta{
    int numero;
    string senha;
    float saldo;
};

void ImprimeSequencial(conta *ponteiroSequencial, int TamanhoDaLista){
    int i;
    for(i = 0; i < TamanhoDaLista; i++){
        cout << i+1 << " - Numero: " << ponteiroSequencial[i].numero << " ----- Senha: " << ponteiroSequencial[i].senha << " ----- Saldo:" << ponteiroSequencial[i].saldo << "\n";
    }
}

void CadastraUsuario(conta *&ponteiroSequencial, int *TamanhoDaLista, int numero, string senha, float saldo){
    if(TamanhoDaLista == 0){
        conta *novaListaSequencial = new conta[1];

        novaListaSequencial[0].numero = numero;
        novaListaSequencial[0].senha = senha;
        novaListaSequencial[0].saldo = 0;

        ponteiroSequencial = novaListaSequencial;
    }
    else{
        conta *novaListaSequencial = new conta[*TamanhoDaLista+1];

        novaListaSequencial[0].numero = numero;
        novaListaSequencial[0].senha = senha;
        novaListaSequencial[0].saldo = 0;

        int i;
        for(i = 0; i < *TamanhoDaLista; i++){
            novaListaSequencial[i+1].numero = ponteiroSequencial[i].numero;
            novaListaSequencial[i+1].senha = ponteiroSequencial[i].senha;
            novaListaSequencial[i+1].saldo = ponteiroSequencial[i].saldo;
        }
        ponteiroSequencial = novaListaSequencial;
    }
    *TamanhoDaLista = *TamanhoDaLista+1;
    cout << "\nConta cadastrada com sucesso!\n";
}

void RemoveUsuario (conta *&ponteiroSequencial, int *TamanhoDaLista, int roc){

    conta *novaListaSequencial = new conta[*TamanhoDaLista-1];

    int i;
    for(i = 0; i < roc; i++){
        novaListaSequencial[i].numero = ponteiroSequencial[i].numero;
        novaListaSequencial[i].senha = ponteiroSequencial[i].senha;
    }

    for(i = roc; i < *TamanhoDaLista; i++){
        novaListaSequencial[i-1].numero = ponteiroSequencial[i].numero;
        novaListaSequencial[i-1].senha = ponteiroSequencial[i].senha;
    }
    ponteiroSequencial = novaListaSequencial;

    *TamanhoDaLista = *TamanhoDaLista-1;
    cout << "Usuario removido com sucesso\n";
}

bool ConfereLogin(conta *ponteiroSequencial, int TamanhoDaLista, int usuario, string login){
    int i = 0, a = 0;
    bool sn;
    for(i = 0; i < TamanhoDaLista; i++){
        if(usuario == ponteiroSequencial[i].numero && login == ponteiroSequencial[i].senha){
            cout << "Login confirmado.";
            a++;
        }
        if(a == 1){
            sn = true;
        }
        else{
            sn = false;
        }
    }
    return sn;
}

void AdicionaDeposito(conta *ponteiroSequencial, int TamanhoDaLista, int usuario, float deposito){
    int i = 0, a = 0;
    for(i = 0; i < TamanhoDaLista; i++){
        if(usuario == ponteiroSequencial[i].numero){
            a++;
        }
        if(a == 1){
            ponteiroSequencial[i].saldo += deposito;
        }
        a = 0;
    }
}

float RespectivoSaldo(conta *ponteiroSequencial, int TamanhoDaLista, int usuario){
    int i, a = 0;
    float o;
    for(i=0;i<TamanhoDaLista;i++){
        if(usuario == ponteiroSequencial[i].numero){
            a++;
        }
        if(a==1){
            o = ponteiroSequencial[i].saldo;
        }
        a=0;
    }
    return o;
}

void RetiraDinheiro(conta *ponteiroSequencial, int TamanhoDaLista, int usuario, float retirar){
    int i = 0, a = 0;
    for(i = 0; i < TamanhoDaLista; i++){
        if(usuario == ponteiroSequencial[i].numero){
            a++;
        }
        if(a == 1){
            ponteiroSequencial[i].saldo -= retirar;
        }
        a = 0;
    }
}

int main(){
    conta *ponteiroSequencial;
    int TamanhoDaLista = 0;
    int op;
    while(true){
        cout << "Banco\n";
        cout << "1 - Cadastro\n";
        cout << "2 - Log in\n";
        cout << "3 - Administrador\n";
        cout << "4 - Sair\n";
        cout << "Digite uma opcao e digite ENTER: ";
        cin >> op;
        if(cin.fail()){
            cout << "\nOpcao invalida, por favor digite um numero\n";
            cin.clear();
            cin.ignore(100,'\n');
            continue;
        }
        else if(op<1 || op>4){
            cout << "\nOpcao invalida, por favor digite um numero de 1 a 3.\n";
        }

        int usuario;
        string login;
        int numero, saldo;
        string senha, confirmasenha;
        switch(op){
            case 1:
            {
                int o = 0;
                system("CLS");
                while(true){
                    cout << "Digite o numero da sua conta: ";
                    cin >> numero;
                    if(cin.fail()){
                        cout << "\nOpcao invalida, por favor digite apenas numeros\n";
                        cin.clear();
                        cin.ignore(100,'\n');
                        continue;
                    }
                    if(numero<10000000 || numero>99999999){
                        cout << "\nO numero deve ter 8 digitos\n";
                        continue;
                    }
                    else{
                        cout << "Digite uma senha: ";
                        cin >> senha;
                        cout << "Confirme sua senha: ";
                        cin >> confirmasenha;
                        if(senha != confirmasenha){
                            cout << "As senhas nao combinam, tente novamente\n";
                            continue;
                        }
                        else{
                            system("CLS");
                            CadastraUsuario(ponteiroSequencial, &TamanhoDaLista, numero, senha, 0.0);
                            break;
                        }
                    }
                }
                break;
            }
            case 2:
            {
                system("CLS");
                while(true){
                    cout << "Numero da conta: ";
                    cin >> usuario;
                    if(cin.fail()){
                        cout << "Opcao invalida, por favor digite apenas numeros\n";
                        cin.clear();
                        cin.ignore(100,'\n');
                        continue;
                    }
                    else if(usuario<10000000 || usuario>99999999){
                        cout << "O numero deve ter 8 digitos\n";
                    }
                    else{
                        cout << "Senha: ";
                        cin >> login;
                        if(ConfereLogin(ponteiroSequencial, TamanhoDaLista, usuario, login) == true){
                            while(true){
                                int rop;
                                cout << "\n\nConta: " << usuario << " --- Saldo: " << RespectivoSaldo(ponteiroSequencial, TamanhoDaLista, usuario) << "\n";
                                cout << "1 - Depositar dinheiro\n";
                                cout << "2 - Retirar dinheiro\n";
                                cout << "3 - Sair\n";
                                cout << "Selecione uma opcao e pressione ENTER: ";
                                cin >> rop;
                                if(cin.fail()){
                                    cout << "\nOpcao invalida, por favor digite apenas numeros\n";
                                    cin.clear();
                                    cin.ignore(100,'\n');
                                    continue;
                                }
                                else if(rop<1 || rop>3){
                                    cout << "\nOpcao invalida, digite um numero de 1 a 3";
                                    continue;
                                }
                                switch(rop){
                                    case 1:
                                        while(true){
                                            float deposito;
                                            cout << "Digite o valor a ser depositado na sua conta: ";
                                            cin >> deposito;
                                            if(cin.fail()){
                                                cout << "\nOpcao invalida, por favor digite apenas numeros\n";
                                                cin.clear();
                                                cin.ignore(100,'\n');
                                                continue;
                                            }
                                            AdicionaDeposito(ponteiroSequencial, TamanhoDaLista, usuario, deposito);
                                            break;
                                        }
                                        continue;
                                    case 2:
                                        float retirar;
                                        while(true){
                                            cout << "Digite o valor a ser retirado da sua conta: ";
                                            cin >> retirar;
                                            if(cin.fail()){
                                                cout << "\nOpcao invalida, por favor digite apenas numeros\n";
                                                cin.clear();
                                                cin.ignore(100,'\n');
                                                continue;
                                            }
                                            if(retirar > RespectivoSaldo(ponteiroSequencial, TamanhoDaLista, usuario)){
                                                cout << "\nImpossivel retirar o dinheiro, voce nao tem essa quantia.\n";
                                                continue;
                                            }
                                            else{
                                                RetiraDinheiro(ponteiroSequencial, TamanhoDaLista, usuario, retirar);
                                            }
                                            break;
                                        }
                                        continue;
                                    case 3:
                                        break;
                                }
                                break;
                            }
                        }
                        else{
                            cout << "\n log in ou senha estao incorretos\n";
                            continue;
                        }
                    }
                    break;
                }
                break;
            }
            case 3:
            {
                int opp;
                string SenhaAdm = "senhadoadm", receptaculo;
                system("CLS");
                cout << "Senha do administrador:";
                cin >> receptaculo;
                if(receptaculo == SenhaAdm){
                    while(true){
                        cout << "\nTela do admin\n";
                        cout << "1 - Listar usuarios\n";
                        cout << "2 - Remover usuario especifico\n";
                        cout << "3 - Sair\n";
                        cout << "Digite o numero de uma opcao e pressione ENTER: ";
                        cin >> opp;
                        if(cin.fail()){
                            cout << "\nOpcao invalida, por favor digite apenas numeros\n";
                            cin.clear();
                            cin.ignore(100,'\n');
                            continue;
                        }
                        else if(opp<1 || opp>3){
                            cout << "\nOpcao invalida, por favor digite um numero de 1 a 3.\n";
                        }
                        switch(opp){
                            case 1:{
                                if(TamanhoDaLista == 0){
                                    cout << "A lista esta vazia\n";
                                }
                                else{
                                    ImprimeSequencial(ponteiroSequencial, TamanhoDaLista);
                                }
                                continue;
                            }
                            case 2:{
                                if(TamanhoDaLista == 0){
                                    cout << "A lista esta vazia, impossivel remover usuarios\n";
                                }
                                else{
                                    int roc;
                                    ImprimeSequencial(ponteiroSequencial, TamanhoDaLista);
                                    cout << "\nDigite o numero correspondente ao usuario que deve ser excluido: ";
                                    cin >> roc;
                                    if(cin.fail()){
                                        cout << "Opcao invalida, por favor digite apenas numeros\n\n";
                                        system("CLS");
                                        cin.clear();
                                        cin.ignore(100,'\n');
                                        continue;
                                    }
                                    else if(roc<1 || roc>TamanhoDaLista){
                                        cout << "Opcao invalida, digite um numero de 1 a " << TamanhoDaLista << "\n";
                                        continue;
                                    }
                                    else{
                                        RemoveUsuario(ponteiroSequencial, &TamanhoDaLista, roc);
                                    }
                                }
                                continue;
                            }
                            case 3:{
                                system("CLS");
                                break;
                            }
                        }
                    break;
                    }
                }
                break;
            }
            case 4:{
                exit(0);
            }

        }
    }
    return 0;
}
