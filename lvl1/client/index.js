const bootstrap=require('./core/bootstrap')

function start(){
    try{
        bootstrap();
    }
    catch(error){
        console.log('error initializing bootstrap function:',error)
    }
}

start();