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
                sh 'bash tests/test.sh ./trabajo_procesos | tee resultado_pruebas.txt'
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
