#include "trem.h"
#include <QtCore>



QMutex leftVertUpper, leftVertLower, rightVertUpper, rightVertLower;
QMutex leftHalfH, rightHalfH, centerH;
QMutex crossLeft, crossRight;


QSemaphore gateLeft(3), gateRight(3);

// Construtor
Trem::Trem(int ID, int x, int y){
    this->ID = ID;
    this->x = x;
    this->y = y;
    this->velocidade = 220;
    this->primeiraExecucao = true;
}

// Thread principal do trem
void Trem::run(){
    while(true){
        // se a velocidade tiver no máximo, fica esperando aqui
        if (this->velocidade == 230) {
            condParada.wait(&mutexParada);
        }

        if (primeiraExecucao){
            primeiraExecucao = false;
            if (ID == 3){ gateRight.acquire(); rightHalfH.lock(); }
            else if (ID == 4){ gateLeft.acquire(); leftHalfH.lock(); }
            else if (ID == 5){ gateLeft.acquire(); leftVertLower.lock(); }
        }
        switch(ID){

        case 1: // Trem 1 - Verde (triângulo superior-esquerdo)
            if (x == 350 && y < 270){

                if (y == 240){
                    while (true){
                        if (crossLeft.tryLock(50)){
                            if (leftHalfH.tryLock(50)){ break; }
                            crossLeft.unlock();
                        }
                        emit updateGUI(ID, x, y);
                        msleep(10);
                    }
                }
                y += 10;
                if (y == 270){ leftVertUpper.unlock(); gateLeft.release(); }
            }
            else if (y == 270 && x > 100){
                // volta pelo horizontal (leftCrossing -> leftVertex)
                if (x == 350){ crossLeft.unlock(); }
                x -= 10;
                if (x == 100){ leftHalfH.unlock(); }
            }
            else {
                // trecho diagonal (leftVertex -> topLeft)
                // pega o vertical um passo antes da curva, assim se tiver
                // que esperar, para antes da curva e não em cima dela
                if (x == 320 && y == 50){ gateLeft.acquire(); leftVertUpper.lock(); }
                x += 10;
                y -= 10;
            }
            emit updateGUI(ID, x, y);
            break;

        case 2: // Trem 2 - Vermelho (retângulo central superior)
            if (y == 20 && x < 650){
                // trilho de cima (topLeft -> topRight)
                // pega o vertical um passo antes da curva (topRight).
                // Esse trem, junto com o T5, passa pelos dois cruzamentos
                // (carrega o centerH de ponta a ponta), então em um trecho
                // do caminho ele precisa segurar vaga nos dois gates ao
                // mesmo tempo. Pra não dar deadlock entre os dois semáforos
                // (T2 esperando o gateLeft com o gateRight na mão, e T5 do
                // jeito contrário), os dois pegam sempre na mesma ordem:
                // primeiro o esquerdo, depois o direito. O T5 já fazia isso
                // naturalmente, então só adiantei a hora que o T2 pega o
                // gateLeft pra cá, em vez de brigar por ele só no nó.
                if (x == 620){ gateLeft.acquire(); gateRight.acquire(); rightVertUpper.lock(); }
                x += 10;
            }
            else if (x == 650 && y < 270){
                // desce pelo vertical da direita (topRight -> rightCrossing)
                // aqui só falta pegar o nó e o trilho, a vaga do gateLeft
                // pro trecho do centerH já foi garantida lá em cima, na
                // ordem certa
                if (y == 240){
                    while (true){
                        if (crossRight.tryLock(50)){
                            if (centerH.tryLock(50)){ break; }
                            crossRight.unlock();
                        }
                        emit updateGUI(ID, x, y);
                        msleep(10); // sem isso fica rodando 100% cpu tentando de novo
                    }
                }
                y += 10;
                if (y == 270){ rightVertUpper.unlock(); gateRight.release(); }
            }
            else if (y == 270 && x > 350){
                // trilho do meio (rightCrossing -> leftCrossing)
                if (x == 650){ crossRight.unlock(); }
                // pega o segundo nó + trilho seguinte de uma vez só
                if (x == 380){
                    while (true){
                        if (crossLeft.tryLock(50)){
                            if (leftVertUpper.tryLock(50)){ break; }
                            crossLeft.unlock();
                        }
                        emit updateGUI(ID, x, y);
                        msleep(10); // sem isso fica rodando 100% cpu tentando de novo
                    }
                }
                x -= 10;
                if (x == 350){ centerH.unlock(); crossLeft.unlock(); gateLeft.release(); }
            }
            else {
                // sobe pelo vertical da esquerda (leftCrossing -> topLeft)
                y -= 10;
                if (y == 20){ leftVertUpper.unlock(); }
            }
            emit updateGUI(ID, x, y);
            break;

        case 3: // Trem 3 - Azul (triângulo superior-direito)
            if (y == 270 && x > 650){
                // trilho horizontal (rightVertex -> rightCrossing)
                // (o rightHalfH já foi pego um passo antes, na curva)
                // pega o nó + trilho seguinte de uma vez (mesma ideia do T1)
                if (x == 680){
                    while (true){
                        if (crossRight.tryLock(50)){
                            if (rightVertUpper.tryLock(50)){ break; }
                            crossRight.unlock();
                        }
                        emit updateGUI(ID, x, y);
                        msleep(10); // sem isso fica rodando 100% cpu tentando de novo
                    }
                }
                x -= 10;
                if (x == 650){ rightHalfH.unlock(); crossRight.unlock(); gateRight.release(); }
            }
            else if (x == 650 && y > 20){
                // sobe pelo vertical da direita (rightCrossing -> topRight)
                y -= 10;
                if (y == 20){ rightVertUpper.unlock(); }
            }
            else {
                // diagonal (topRight -> rightVertex)
                // pega o horizontal um passo antes da curva (rightVertex)
                if (x == 870 && y == 240){ gateRight.acquire(); rightHalfH.lock(); }
                x += 10;
                y += 10;
            }
            emit updateGUI(ID, x, y);
            break;

        case 4: // Trem 4 - Laranja (triângulo inferior-esquerdo)
            if (y == 270 && x < 350){
                // trilho horizontal (leftVertex -> leftCrossing)
                // (o leftHalfH já foi pego um passo antes, na curva)
                // pega o nó + trilho seguinte de uma vez (mesma ideia do T1)
                if (x == 320){
                    while (true){
                        if (crossLeft.tryLock(50)){
                            if (leftVertLower.tryLock(50)){ break; }
                            crossLeft.unlock();
                        }
                        emit updateGUI(ID, x, y);
                        msleep(10); // sem isso fica rodando 100% cpu tentando de novo
                    }
                }
                x += 10;
                if (x == 350){ leftHalfH.unlock(); crossLeft.unlock(); gateLeft.release(); }
            }
            else if (x == 350 && y < 520){
                // desce pelo vertical da esquerda (leftCrossing -> bottomLeft)
                y += 10;
                if (y == 520){ leftVertLower.unlock(); }
            }
            else {
                // diagonal (bottomLeft -> leftVertex)
                // pega o horizontal um passo antes da curva (leftVertex)
                if (x == 130 && y == 300){ gateLeft.acquire(); leftHalfH.lock(); }
                x -= 10;
                y -= 10;
            }
            emit updateGUI(ID, x, y);
            break;

        case 5: // Trem 5 - Ciano (retângulo central inferior)
            if (x == 350 && y > 270){
                // sobe pelo vertical da esquerda (bottomLeft -> leftCrossing)
                // (o leftVertLower já foi pego um passo antes, na curva)
                // aqui pega o nó + trilho + a vaga do gate direito tudo
                // junto, porque o centerH é o trecho que esse trem vai
                // carregar até o cruzamento da direita, então já precisa
                // garantir a vaga de lá agora (é o mesmo esquema do T2, só
                // que espelhado)
                if (y == 300){
                    while (true){
                        if (crossLeft.tryLock(50)){
                            if (centerH.tryLock(50)){
                                if (gateRight.tryAcquire(1, 50)){ break; }
                                centerH.unlock();
                            }
                            crossLeft.unlock();
                        }
                        emit updateGUI(ID, x, y);
                        msleep(10); // sem isso fica rodando 100% cpu tentando de novo
                    }
                }
                y -= 10;
                if (y == 270){ leftVertLower.unlock(); crossLeft.unlock(); gateLeft.release(); }
            }
            else if (y == 270 && x < 650){
                // trilho do meio (leftCrossing -> rightCrossing)
                // pega o segundo nó + trilho seguinte de uma vez só
                if (x == 620){
                    while (true){
                        if (crossRight.tryLock(50)){
                            if (rightVertLower.tryLock(50)){ break; }
                            crossRight.unlock();
                        }
                        emit updateGUI(ID, x, y);
                        msleep(10); // sem isso fica rodando 100% cpu tentando de novo
                    }
                }
                x += 10;
                if (x == 650){ centerH.unlock(); crossRight.unlock(); gateRight.release(); }
            }
            else if (x == 650 && y < 520){
                // desce pelo vertical da direita (rightCrossing -> bottomRight)
                y += 10;
                if (y == 520){ rightVertLower.unlock(); }
            }
            else {
                // trilho de baixo (bottomRight -> bottomLeft)
                // pega o vertical um passo antes da curva (bottomLeft)
                if (x == 380){ gateLeft.acquire(); leftVertLower.lock(); }
                x -= 10;
            }
            emit updateGUI(ID, x, y);
            break;

        case 6: // Trem 6 - Roxo (triângulo inferior-direito)
            if (x == 650 && y > 270){
                // sobe pelo vertical da direita (bottomRight -> rightCrossing)
                // (o rightVertLower já foi pego um passo antes, na curva)
                // pega o nó + trilho seguinte de uma vez (mesma ideia do T1)
                if (y == 300){
                    while (true){
                        if (crossRight.tryLock(50)){
                            if (rightHalfH.tryLock(50)){ break; }
                            crossRight.unlock();
                        }
                        emit updateGUI(ID, x, y);
                        msleep(10); // sem isso fica rodando 100% cpu tentando de novo
                    }
                }
                y -= 10;
                if (y == 270){ rightVertLower.unlock(); crossRight.unlock(); gateRight.release(); }
            }
            else if (y == 270 && x < 900){
                // volta pelo horizontal (rightCrossing -> rightVertex)
                x += 10;
                if (x == 900){ rightHalfH.unlock(); }
            }
            else {
                // diagonal (rightVertex -> bottomRight)
                // pega o vertical um passo antes da curva (bottomRight)
                if (x == 680 && y == 490){ gateRight.acquire(); rightVertLower.lock(); }
                x -= 10;
                y += 10;
            }
            emit updateGUI(ID, x, y);
            break;

        default:
            break;
        }
        msleep(this->velocidade);
    }
}

// muda a velocidade do trem
void Trem::atualizarVelocidade(int velocidade){
    this->velocidade = 230 - velocidade;
}

// avisa o trem pra sair do wait()
void Trem::startTrem() {
    condParada.wakeAll();
}

// libera todos os mutex (usado quando a aplicação fecha)
void Trem::desbloquearMutexes() {
    // QMutexLocker garante que tudo é destravado ao sair do escopo
    QMutexLocker l1(&leftVertUpper);
    QMutexLocker l2(&leftVertLower);
    QMutexLocker l3(&rightVertUpper);
    QMutexLocker l4(&rightVertLower);
    QMutexLocker l5(&leftHalfH);
    QMutexLocker l6(&rightHalfH);
    QMutexLocker l7(&centerH);
    QMutexLocker l8(&crossLeft);
    QMutexLocker l9(&crossRight);
}