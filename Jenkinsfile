pipeline {
    agent any

    options {
        timeout(time: 5, unit: 'MINUTES')
        timestamps()
        buildDiscarder(logRotator(numToKeepStr: '10'))
    }

    stages {
        stage('Entorno') {
            steps {
                sh 'gcc --version | head -n 1'
                sh 'make --version | head -n 1'
                sh 'ls -la'
            }
        }
        stage('Compilar') {
            steps {
                sh 'make clean'
                sh 'make'
            }
        }
        stage('Pruebas') {
            steps {
                // Se guarda la salida en un fichero y se conserva el codigo de salida de las pruebas
                sh '''
                    bash tests/test.sh ./trabajo_procesos > resultado_pruebas.txt
                    codigo=$?
                    cat resultado_pruebas.txt
                    exit $codigo
                '''
            }
        }
    }

    post {
        always {
            archiveArtifacts artifacts: 'trabajo_procesos, resultado_pruebas.txt', allowEmptyArchive: true
        }
        success { echo 'Build correcto: compila y pasa todas las pruebas' }
        failure { echo 'Build fallido: revisa Console Output' }
    }
}
