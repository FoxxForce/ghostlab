import java.io.*;
import java.net.*;
import java.util.Scanner;

public class Request{
    private BufferedReader br;
    private PrintWriter pw;
    private OutputStream os;
    public Request(BufferedReader br, PrintWriter pw, OutputStream os){
        this.br = br;
        this.pw = pw;
        this.os = os;
    }
    
    public void request(){
        try{
            recvReplyGAME();
            BufferedReader sys = new BufferedReader(new InputStreamReader(System.in));
            char[] buf = new char[5];
            sys.read(buf,0,5);
            String req = new String(buf);
            if(req.equals("NEWPL")){
                sendRequestNEPLW();
                recvReplyNEPLW();
            }else if(req.equals("GAME?")){
                sendRequestGAME();
                recvReplyGAME();
            }else if(req.equals("LIST?")){
                sendRequestLIST();
                recvReplyLIST();
            }else if(req.equals("UNREG")){
                sendRequestUNREG();
                recvReplyUNREG();
            }else if(req.equals("SIZE?")){
                sendRequestSIZE();
                recvReplySIZE();
            }else{
                System.out.println("Commande non reconnue");
            }
        } catch(Exception e){
            e.printStackTrace();
        }
    }

    public void sendRequestSIZE() throws Exception{
        Scanner in = new Scanner(System.in);
        System.out.println("Entrez le numéro de la partie :");
        int val = in.nextInt();
        byte m = (byte)val;
        byte[] mess = "SIZE? m***".getBytes();
        mess[6] = m;
        os.write(mess);
        os.flush();
    }

    public void sendRequestUNREG() throws Exception{
        pw.print("UNREG***");
        pw.flush();
    }
    public void sendRequestGAME() throws Exception{
        pw.print("GAME?***");
        pw.flush();
    }

    public void sendRequestLIST() throws Exception{
        Scanner in = new Scanner(System.in);
        System.out.println("Entrez le numéro de la partie :");
        int val = in.nextInt();
        byte m = (byte)val;
        byte[] mess = "LIST? m***".getBytes();
        mess[6] = m;
        os.write(mess);
        os.flush();
    }

    public void sendRequestNEPLW() throws Exception{
        Scanner in = new Scanner(System.in);
        System.out.println("Entrez un identifiant (8 caractères exactement) :");
        String id = in.nextLine();
        System.out.println("Entrez un port (4 chiffres) :");
        String port = in.nextLine();
        pw.print("NEWPL "+id+" "+port+"***");
        pw.flush();
    }

    public void recvReplyUNREG() throws Exception{
        char[] buf = new char[5];
        br.read(buf,0,5);
        String req = new String(buf);

    }
    public void recvReplyNEPLW() throws Exception{
        char[] buf = new char[5];
        br.read(buf,0,5);
        String req = new String(buf);

    }

    public void recvReplySIZE() throws Exception{
        char[] buf = new char[5];
        br.read(buf,0,5);
        String req = new String(buf);
    }
    public void recvReplyGAME() throws Exception{
        char[] buf = new char[5];
        br.read(buf,0,5);
        String req = new String(buf);
        if(req.equals("GAMES")){
            buf = new char[5];
            br.read(buf,0,5);
            byte nbGames = (byte) buf[1];
            System.out.println("Il y a actuellement "+nbGames+" parties disponibles.");
            buf = new char[12*nbGames];
            br.read(buf,0,12*nbGames);
            for(int i=0; i<nbGames; i++){
                System.out.println("Partie " + (byte) buf[6+12*i] + " : Nombre de joueurs " + (byte) buf[8+12*i]);
            }
        }else{
            System.out.println("Erreur recvReplyGAME");
        }
    }
    public void recvReplyLIST() throws Exception{
        char[] buf = new char[5];
        br.read(buf,0,5);
        String req = new String(buf);
        if(req.equals("LIST!")){
            buf = new char[7];
            br.read(buf,0,7);
            byte numGame = (byte) buf[1];
            byte nbPlayers = (byte) buf[3];
            System.out.println("Il y a actuellement "+nbPlayers+" joueurs dans la partie " + numGame + ".");
            buf = new char[17*nbPlayers];
            br.read(buf,0,17*nbPlayers);
            StringBuffer message = new StringBuffer();
            message.append(buf, 0, 17*nbPlayers);
            for(int i=0; i<nbPlayers; i++){
                System.out.println(message.substring(6+17*i,14+17*i));
            }
        }
        else if(req.equals("DUNNO")){
            buf = new char[3];
            br.read(buf,0,3);
            System.out.println("La partie demandée n'existe pas.");
        }
        else{
            System.out.println("Erreur recvReplyLIST");
        }
    }
}