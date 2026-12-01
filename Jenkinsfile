pipeline {
    agent any

    stages {
        stage('Compilar') {
            steps {
                sh 'gcc -Wall -o hola hola.c'
            }
        }
        stage('Probar') {
            steps {
                sh 'bash test.sh'
            }
        }
    }

    post {
        success { echo 'Build correcto' }
        failure { echo 'Build fallido' }
        always  { archiveArtifacts artifacts: 'hola', allowEmptyArchive: true }
    }
}